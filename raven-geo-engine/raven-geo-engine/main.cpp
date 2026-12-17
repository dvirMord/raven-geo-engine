#include <cstdlib>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <spdlog/spdlog.h>
#include "Common/Constants.hpp"
#include "Common/DotEnv.hpp"
#include "Math/GeoCalculator.hpp"
#include "Terrain/GeoTiffHeightProvider.hpp"
#include "RayMarching/BlockSkipRayMarcher.hpp"
#include "Network/EngineHttpServer.hpp"
#include "Network/UavManagerClient.hpp"
#include "Live/LiveStreamManager.hpp"

using RayMarching::BlockSkipRayMarcher;
using Terrain::GeoTiffHeightProvider;

namespace
{
	std::vector<std::string> readTilePaths()
	{
		std::vector<std::string> tilePaths;
		for (const char* envVarName : Constants::GeoTiff::TILE_PATH_ENV_VARS)
		{
			const char* tilePath = std::getenv(envVarName);
			if (tilePath == nullptr)
			{
				spdlog::warn(Constants::Logs::TILE_PATH_ENV_MISSING, envVarName);
				continue;
			}
			tilePaths.push_back(tilePath);
		}
		return tilePaths;
	}
}

int main()
{
    spdlog::info(Constants::Logs::ENGINE_STARTING);

    Common::loadDotEnv(Constants::DotEnv::FILE_NAME);

    const char* uavManagerUrl = std::getenv(Constants::DotEnv::UAV_MANAGER_URL_ENV_VAR);
    if (uavManagerUrl == nullptr)
    {
        spdlog::error(Constants::Logs::UAV_MANAGER_URL_MISSING, Constants::DotEnv::UAV_MANAGER_URL_ENV_VAR, Constants::DotEnv::UAV_MANAGER_URL_ENV_VAR);
        return 1;
    }

    const char* engineUrl = std::getenv(Constants::DotEnv::ENGINE_URL_ENV_VAR);
    if (engineUrl == nullptr)
    {
        spdlog::error(Constants::Logs::ENGINE_URL_MISSING, Constants::DotEnv::ENGINE_URL_ENV_VAR, Constants::DotEnv::ENGINE_URL_ENV_VAR);
        return 1;
    }

    // load every terrain tile once, before any frame arrives.
    // created first so it outlives the calculator that borrows it
    GeoTiffHeightProvider heightProvider(readTilePaths());

	BlockSkipRayMarcher rayMarcher(heightProvider);

    auto calculator = std::make_shared<Math::GeoCalculator>();

	Network::UavManagerClient uavManagerClient(uavManagerUrl);
	Live::LiveStreamManager liveStreamManager(*calculator, rayMarcher, uavManagerClient);

	Network::EngineHttpServer engineHttpServer(*calculator, rayMarcher, liveStreamManager);
	if (!engineHttpServer.start())
	{
		return 1;
	}

	uavManagerClient.registerWebhook(std::string(engineUrl) + Constants::EngineHttpServer::DEVICES_CHANGED_ROUTE);
	liveStreamManager.syncWithUavManager();

    spdlog::info(Constants::Logs::RUNNING_WAITING);
    std::cin.get();

    spdlog::info(Constants::Logs::ENGINE_STOPPING);
	engineHttpServer.stop();
	liveStreamManager.stopAll();

    return 0;
}
