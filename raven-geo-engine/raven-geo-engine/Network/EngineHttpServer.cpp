#include "EngineHttpServer.hpp"
#include <spdlog/spdlog.h>
#include <optional>
#include "../Common/Constants.hpp"
#include "../Models/TelemetryFrame.hpp"
#include "../Models/PixelSelection.hpp"
#include "../Models/GroundIntersection.hpp"
#include "../Models/RayHitResult.hpp"
#include "TelemetryJsonParser.hpp"
#include "../Models/RayResponseRo.hpp"
#include "../Models/Ray.hpp"

using Models::TelemetryFrame;
using Models::PixelSelection;
using Models::GroundIntersection;
using Models::RayHitResult;
using Models::Ray;
using Models::RayHitStatus;
using Models::RayResponseRo;
using nlohmann::json;

namespace
{
	PixelSelection parsePixelSelection(const json& pixelJson)
	{
		PixelSelection pixel{};
		pixel.selectedPixelX = pixelJson.at(Constants::RayRequestJsonKeys::SELECTED_PIXEL_X).get<double>();
		pixel.selectedPixelY = pixelJson.at(Constants::RayRequestJsonKeys::SELECTED_PIXEL_Y).get<double>();
		pixel.imageWidthPixels = pixelJson.at(Constants::RayRequestJsonKeys::IMAGE_WIDTH_PIXELS).get<double>();
		pixel.imageHeightPixels = pixelJson.at(Constants::RayRequestJsonKeys::IMAGE_HEIGHT_PIXELS).get<double>();
		return pixel;
	}
	const char* hitStatusToString(RayHitStatus hitStatus)
	{
		switch (hitStatus)
		{
		case RayHitStatus::Hit:
			return Constants::RayResponseJsonKeys::STATUS_HIT;
		case RayHitStatus::NoTerrainData:
			return Constants::RayResponseJsonKeys::STATUS_NO_TERRAIN_DATA;
		default:
			return Constants::RayResponseJsonKeys::STATUS_MISS;
		}
	}

	json toJson(const Models::RayResponseRo& rayResponse)
	{
		namespace Keys = Constants::RayResponseJsonKeys;
		const Ray& ray = rayResponse.ray;

		json rayJson;
		rayJson[Keys::ORIGIN][Keys::LATITUDE] = ray.origin.getX();
		rayJson[Keys::ORIGIN][Keys::LONGITUDE] = ray.origin.getY();
		rayJson[Keys::ORIGIN][Keys::ALTITUDE_METERS] = ray.origin.getZ();
		rayJson[Keys::DIRECTION][Keys::NORTH] = ray.direction.getX();
		rayJson[Keys::DIRECTION][Keys::EAST] = ray.direction.getY();
		rayJson[Keys::DIRECTION][Keys::DOWN] = ray.direction.getZ();

		json result;
		result[Keys::RAY] = rayJson;
		result[Keys::HIT_STATUS] = hitStatusToString(rayResponse.hitResult.hitStatus);

		if (rayResponse.hitResult.intersectionPoint.has_value())
		{
			const GroundIntersection& hitPoint = rayResponse.hitResult.intersectionPoint.value();
			result[Keys::HIT][Keys::LATITUDE] = hitPoint.latitude;
			result[Keys::HIT][Keys::LONGITUDE] = hitPoint.longitude;
			result[Keys::HIT][Keys::ALTITUDE_METERS] = hitPoint.altitudeMeters;
			result[Keys::HIT][Keys::SLANT_RANGE_METERS] = hitPoint.slantRangeMeters;
		}

		return result;
	}

	std::optional<const char*> validatePixel(const PixelSelection& pixel)
	{
		if (pixel.imageWidthPixels <= 0 || pixel.imageHeightPixels <= 0)
			return Constants::RayHttpErrors::IMAGE_SIZE_INVALID;

		bool isInsideImage = pixel.selectedPixelX >= 0 && pixel.selectedPixelX <= pixel.imageWidthPixels
			&& pixel.selectedPixelY >= 0 && pixel.selectedPixelY <= pixel.imageHeightPixels;
		if (!isInsideImage)
			return Constants::RayHttpErrors::PIXEL_OUTSIDE_IMAGE;
		return std::nullopt;
	}

	void sendBadRequest(httplib::Response& response, const char* errorMessage, const std::vector<std::string>& missingFields = {})
	{
		json errorJson;
		errorJson[Constants::RayResponseJsonKeys::ERROR_MESSAGE] = errorMessage;
		spdlog::warn(Constants::Logs::HTTP_RAY_BAD_REQUEST, errorMessage);
		if (!missingFields.empty())
		{
			errorJson[Constants::RayResponseJsonKeys::MISSING_FIELDS] = missingFields;
		}

		response.status = Constants::EngineHttpServer::STATUS_BAD_REQUEST;
		response.set_content(errorJson.dump(), Constants::EngineHttpServer::JSON_CONTENT_TYPE);
	}
}

namespace Network
{
	EngineHttpServer::EngineHttpServer(Math::IGeoCalculator& calculator, const RayMarching::IRayMarching& rayMarcher,
		Live::LiveStreamManager& liveStreamManager)
		:_calculator(calculator), _rayMarcher(rayMarcher), _liveStreamManager(liveStreamManager)
	{}

	EngineHttpServer::~EngineHttpServer()
	{
		this->stop(); 
	}

	bool EngineHttpServer::start()
	{
		this->_server.Post(Constants::EngineHttpServer::RAY_ROUTE,
			[this](const httplib::Request& request, httplib::Response& response)
			{
				this->handleRayRequest(request,response);
			});

		this->_server.Post(Constants::EngineHttpServer::DEVICES_CHANGED_ROUTE,
			[this](const httplib::Request&, httplib::Response& response)
			{
				this->handleDevicesChanged(response);
			});

		// bind here and not in the thread, so a taken port is known right away
		if (!this->_server.bind_to_port(Constants::EngineHttpServer::HOST, Constants::EngineHttpServer::PORT))
		{
			spdlog::error(Constants::Logs::HTTP_SERVER_BIND_FAILED, Constants::EngineHttpServer::HOST, Constants::EngineHttpServer::PORT);
			return false;
		}

		this->_serverThread = std::thread([this]()
		{
			this->_server.listen_after_bind();
		});

		spdlog::info(Constants::Logs::HTTP_SERVER_LISTENING, Constants::EngineHttpServer::HOST, Constants::EngineHttpServer::PORT);
		return true;
	}

	void EngineHttpServer::stop()
	{
		this->_server.stop();
		if (this->_serverThread.joinable())
		{
			this->_serverThread.join();
		}
	}

	void EngineHttpServer::handleDevicesChanged(httplib::Response& response)
	{
		spdlog::info(Constants::Logs::DEVICES_CHANGED_RECEIVED);

		if (!this->_liveStreamManager.syncWithUavManager())
		{
			spdlog::error(Constants::Logs::DEVICES_CHANGED_SYNC_FAILED);
			response.status = Constants::EngineHttpServer::STATUS_INTERNAL_ERROR;
			return;
		}

		response.status = Constants::EngineHttpServer::STATUS_OK;
	}

	void EngineHttpServer::handleRayRequest(const httplib::Request& request, httplib::Response& response)
	{
		try
		{
			json requestJson = json::parse(request.body);
			PixelSelection pixel = parsePixelSelection(requestJson.at(Constants::RayRequestJsonKeys::PIXEL));
			TelemetryFrame frame = parseTelemetryFrame(requestJson.at(Constants::RayRequestJsonKeys::TELEMETRY));

			if (std::optional<const char*> pixelError = validatePixel(pixel))
			{
				sendBadRequest(response, pixelError.value());
				return;
			}

			std::vector<std::string> missingFields = this->_calculator.findMissingRayFields(frame, pixel);
			if (!missingFields.empty())
			{
				sendBadRequest(response, Constants::RayHttpErrors::TELEMETRY_FIELDS_MISSING, missingFields);
				return;
			}

			Ray ray = this->_calculator.calculateRay(frame, pixel);
			RayHitResult hit = this->_rayMarcher.getFirstHit(ray);

			RayResponseRo rayResponse{ ray, hit };
			spdlog::info(Constants::Logs::HTTP_RAY_ANSWERED, pixel.selectedPixelX, pixel.selectedPixelY, hitStatusToString(hit.hitStatus));
			response.status = Constants::EngineHttpServer::STATUS_OK;
			response.set_content(toJson(rayResponse).dump(), Constants::EngineHttpServer::JSON_CONTENT_TYPE);
		}
		catch (const json::parse_error&)
		{
			sendBadRequest(response, Constants::RayHttpErrors::INVALID_JSON);
		}
		catch (const json::exception& ex)
		{
			sendBadRequest(response, ex.what());
		}
	}
}