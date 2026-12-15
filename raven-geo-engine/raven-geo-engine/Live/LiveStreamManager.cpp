#include "LiveStreamManager.hpp"
#include <optional>
#include <set>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/ranges.h>
#include "../Common/Constants.hpp"
#include "../Network/TcpSocketReceiver.hpp"
#include "../Models/RayHitResult.hpp"

using Models::TelemetryFrame;
using Models::GroundIntersection;
using Models::RayHitResult;
using Models::RayHitStatus;
using std::nullopt;

namespace
{
	// the live stream has no chosen pixel - the ray goes through the image center
	const std::optional<Models::PixelSelection> LIVE_STREAM_PIXEL = nullopt;

	void logHitPoint(const TelemetryFrame& frame, const GroundIntersection& hitPoint, Math::IGeoCalculator& calculator)
	{
		if (frame.frameCenterLatitude != nullopt && frame.frameCenterLongitude != nullopt)
		{
			double errorMeters = calculator.haversineDistanceMeters(
				hitPoint.latitude, hitPoint.longitude, frame.frameCenterLatitude.value(), frame.frameCenterLongitude.value());

			spdlog::info(Constants::Logs::CALC_GROUND_INTERSECTION_ERROR,
				hitPoint.latitude, hitPoint.longitude, hitPoint.altitudeMeters, hitPoint.slantRangeMeters, errorMeters);
		}
		else
		{
			spdlog::info(Constants::Logs::CALC_GROUND_INTERSECTION,
				hitPoint.latitude, hitPoint.longitude, hitPoint.altitudeMeters, hitPoint.slantRangeMeters);
			spdlog::warn(Constants::Logs::FRAME_CENTER_LATITUDE_AND_LONGITUDE_MISSING);
		}
	}
}

namespace Live
{
	LiveStreamManager::LiveStreamManager(Math::IGeoCalculator& calculator, const RayMarching::IRayMarching& rayMarcher)
		: _calculator(calculator), _rayMarcher(rayMarcher)
	{
	}

	LiveStreamManager::~LiveStreamManager()
	{
		stopAll();
	}

	void LiveStreamManager::syncDrones(const std::vector<std::string>& droneIds)
	{
		std::lock_guard<std::mutex> lock(_receiversMutex);
		std::set<std::string> wantedDroneIds(droneIds.begin(), droneIds.end());

		for (auto it = _receiversByDroneId.begin(); it != _receiversByDroneId.end();)
		{
			if (wantedDroneIds.contains(it->first))
			{
				++it;
				continue;
			}
			it->second->stop();
			spdlog::info(Constants::Logs::LIVE_DRONE_STOPPED, it->first);
			it = _receiversByDroneId.erase(it);
		}

		for (const std::string& droneId : wantedDroneIds)
		{
			if (!_receiversByDroneId.contains(droneId))
			{
				startReceiver(droneId);
			}
		}
	}

	void LiveStreamManager::stopAll()
	{
		std::lock_guard<std::mutex> lock(_receiversMutex);
		for (auto& [droneId, receiver] : _receiversByDroneId)
		{
			receiver->stop();
		}
		_receiversByDroneId.clear();
	}

	void LiveStreamManager::startReceiver(const std::string& droneId)
	{
		auto receiver = std::make_unique<Network::TcpSocketReceiver>(
			Constants::Network::DEFAULT_HOST, Constants::Network::LTS_SOCKET_PORT, droneId);

		receiver->start([this, droneId, frameNumber = std::uint64_t{ 0 }](const TelemetryFrame& frame) mutable
		{
			handleFrame(droneId, ++frameNumber, frame);
		});

		_receiversByDroneId.emplace(droneId, std::move(receiver));
		spdlog::info(Constants::Logs::LIVE_DRONE_STARTED, droneId);
	}

	// runs on the receiver's own thread
	void LiveStreamManager::handleFrame(const std::string& droneId, std::uint64_t frameNumber, const TelemetryFrame& frame)
	{
		spdlog::info(Constants::Logs::LIVE_FRAME_START, droneId, frameNumber);

		// a missing ray input would silently become a wrong ray, so skip the frame
		std::vector<std::string> missingFields = _calculator.findMissingRayFields(frame, LIVE_STREAM_PIXEL);
		if (!missingFields.empty())
		{
			spdlog::warn(Constants::Logs::RAY_FIELDS_MISSING, fmt::join(missingFields, ", "));
			return;
		}

		Models::Ray ray = _calculator.calculateRay(frame, LIVE_STREAM_PIXEL);
		RayHitResult hitPoint = _rayMarcher.getFirstHit(ray);

		switch (hitPoint.hitStatus)
		{
		case RayHitStatus::Hit:
			logHitPoint(frame, hitPoint.intersectionPoint.value(), _calculator);
			break;
		case RayHitStatus::Miss:
			spdlog::info(Constants::Logs::RAY_MARCH_MISS, Constants::RayMarching::MAX_RAY_DISTANCE_METERS);
			break;
		case RayHitStatus::NoTerrainData:
			spdlog::warn(Constants::Logs::RAY_MARCH_NO_TERRAIN_DATA);
			break;
		}
	}
}
