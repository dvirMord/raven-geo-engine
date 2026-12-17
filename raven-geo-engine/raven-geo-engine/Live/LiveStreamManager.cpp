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

	// ray.origin holds the drone: X = latitude, Y = longitude, Z = altitude
	void logHit(const std::string& droneId, std::uint64_t frameNumber, const TelemetryFrame& frame,
		const Models::Ray& ray, const GroundIntersection& hitPoint, Math::IGeoCalculator& calculator)
	{
		if (frame.frameCenterLatitude != nullopt && frame.frameCenterLongitude != nullopt)
		{
			double errorMeters = calculator.haversineDistanceMeters(
				hitPoint.latitude, hitPoint.longitude, frame.frameCenterLatitude.value(), frame.frameCenterLongitude.value());

			spdlog::info(Constants::Logs::LIVE_FRAME_HIT, droneId, frameNumber,
				ray.origin.getX(), ray.origin.getY(), ray.origin.getZ(),
				hitPoint.latitude, hitPoint.longitude, hitPoint.altitudeMeters, hitPoint.slantRangeMeters, errorMeters);
		}
		else
		{
			spdlog::info(Constants::Logs::LIVE_FRAME_HIT_NO_FRAME_CENTER, droneId, frameNumber,
				ray.origin.getX(), ray.origin.getY(), ray.origin.getZ(),
				hitPoint.latitude, hitPoint.longitude, hitPoint.altitudeMeters, hitPoint.slantRangeMeters);
		}
	}
}

namespace Live
{
	LiveStreamManager::LiveStreamManager(Math::IGeoCalculator& calculator, const RayMarching::IRayMarching& rayMarcher,
		Network::UavManagerClient& uavManagerClient)
		: _calculator(calculator), _rayMarcher(rayMarcher), _uavManagerClient(uavManagerClient)
	{
	}

	LiveStreamManager::~LiveStreamManager()
	{
		stopAll();
	}

	bool LiveStreamManager::syncWithUavManager()
	{
		// locked before the request, so an older list can't overwrite a newer one
		std::lock_guard<std::mutex> lock(_receiversMutex);

		std::optional<std::vector<std::string>> droneIds = _uavManagerClient.getActiveDroneIds();
		if (!droneIds.has_value())
		{
			return false;
		}

		syncDrones(droneIds.value());
		return true;
	}

	void LiveStreamManager::syncDrones(const std::vector<std::string>& droneIds)
	{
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

	// runs on the receiver's own thread. every outcome is one log call, so two drones can't mix their lines
	void LiveStreamManager::handleFrame(const std::string& droneId, std::uint64_t frameNumber, const TelemetryFrame& frame)
	{
		// a missing ray input would silently become a wrong ray, so skip the frame
		std::vector<std::string> missingFields = _calculator.findMissingRayFields(frame, LIVE_STREAM_PIXEL);
		if (!missingFields.empty())
		{
			spdlog::warn(Constants::Logs::LIVE_FRAME_SKIPPED, droneId, frameNumber, fmt::join(missingFields, ", "));
			return;
		}

		Models::Ray ray = _calculator.calculateRay(frame, LIVE_STREAM_PIXEL);
		RayHitResult hitPoint = _rayMarcher.getFirstHit(ray);

		switch (hitPoint.hitStatus)
		{
		case RayHitStatus::Hit:
			logHit(droneId, frameNumber, frame, ray, hitPoint.intersectionPoint.value(), _calculator);
			break;
		case RayHitStatus::Miss:
			spdlog::info(Constants::Logs::LIVE_FRAME_MISS, droneId, frameNumber,
				ray.origin.getX(), ray.origin.getY(), ray.origin.getZ(), Constants::RayMarching::MAX_RAY_DISTANCE_METERS);
			break;
		case RayHitStatus::NoTerrainData:
			spdlog::warn(Constants::Logs::LIVE_FRAME_NO_TERRAIN_DATA, droneId, frameNumber,
				ray.origin.getX(), ray.origin.getY(), ray.origin.getZ());
			break;
		}
	}
}
