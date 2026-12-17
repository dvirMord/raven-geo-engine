#include "UavManagerClient.hpp"
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>
#include <spdlog/fmt/ranges.h>
#include "../Common/Constants.hpp"

using nlohmann::json;

namespace
{
	bool hasTelemetryChannel(const json& deviceJson)
	{
		for (const json& channelJson : deviceJson.at(Constants::DeviceJsonKeys::CHANNELS))
		{
			if (channelJson.at(Constants::DeviceJsonKeys::TYPE) == Constants::DeviceJsonKeys::CHANNEL_TYPE_TELEMETRY)
			{
				return true;
			}
		}
		return false;
	}

	bool isLiveTelemetryDrone(const json& deviceJson)
	{
		bool isActive = deviceJson.at(Constants::DeviceJsonKeys::STATE) == Constants::DeviceJsonKeys::STATE_ACTIVE;
		return isActive && hasTelemetryChannel(deviceJson);
	}
}

namespace Network
{
	UavManagerClient::UavManagerClient(const std::string& uavManagerUrl)
		: _uavManagerUrl(uavManagerUrl), _client(uavManagerUrl)
	{
		_client.set_connection_timeout(Constants::UavManager::REQUEST_TIMEOUT_SECONDS);
		_client.set_read_timeout(Constants::UavManager::REQUEST_TIMEOUT_SECONDS);
	}

	std::optional<std::vector<std::string>> UavManagerClient::getActiveDroneIds()
	{
		httplib::Result result = _client.Get(Constants::UavManager::DEVICES_ROUTE);

		if (!result)
		{
			spdlog::error(Constants::Logs::UAV_MANAGER_NO_ANSWER, _uavManagerUrl, httplib::to_string(result.error()));
			return std::nullopt;
		}

		if (result->status != Constants::UavManager::STATUS_OK)
		{
			spdlog::error(Constants::Logs::UAV_MANAGER_BAD_STATUS, result->status);
			return std::nullopt;
		}

		try
		{
			json devicesJson = json::parse(result->body);
			std::vector<std::string> droneIds;

			for (const json& deviceJson : devicesJson)
			{
				if (isLiveTelemetryDrone(deviceJson))
				{
					droneIds.push_back(deviceJson.at(Constants::DeviceJsonKeys::ID).get<std::string>());
				}
			}

			spdlog::info(Constants::Logs::UAV_MANAGER_DRONES_FOUND, droneIds.size(), fmt::join(droneIds, ", "));
			return droneIds;
		}
		catch (const json::exception& ex)
		{
			spdlog::error(Constants::Logs::UAV_MANAGER_BAD_JSON, ex.what());
			return std::nullopt;
		}
	}

	bool UavManagerClient::registerWebhook(const std::string& webhookUrl)
	{
		json requestJson;
		requestJson[Constants::UavManager::WEBHOOK_URL_KEY] = webhookUrl;

		httplib::Result result = _client.Post(Constants::UavManager::WEBHOOKS_ROUTE,
			requestJson.dump(), Constants::EngineHttpServer::JSON_CONTENT_TYPE);

		if (!result)
		{
			spdlog::error(Constants::Logs::WEBHOOK_REGISTER_FAILED, webhookUrl, httplib::to_string(result.error()));
			return false;
		}

		if (result->status != Constants::UavManager::STATUS_NO_CONTENT)
		{
			spdlog::error(Constants::Logs::WEBHOOK_REGISTER_FAILED, webhookUrl, result->status);
			return false;
		}

		spdlog::info(Constants::Logs::WEBHOOK_REGISTERED, webhookUrl);
		return true;
	}
}
