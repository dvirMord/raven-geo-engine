#pragma once
#include <thread>
#include <httplib.h>
#include "../Math/IGeoCalculator.hpp"
#include "../RayMarching/IRayMarching.hpp"
#include "../Live/LiveStreamManager.hpp"

using Models::RayHitResult;

namespace Network
{
    class EngineHttpServer
    {
    public:
        EngineHttpServer(Math::IGeoCalculator& calculator, const RayMarching::IRayMarching& rayMarcher,
            Live::LiveStreamManager& liveStreamManager);
        ~EngineHttpServer();          

        // false when the port can't be taken
        bool start();              
        void stop();

    private:
        void handleRayRequest(const httplib::Request& request, httplib::Response& response);
        void handleDevicesChanged(httplib::Response& response);

        Math::IGeoCalculator& _calculator;
        const RayMarching::IRayMarching& _rayMarcher;
        Live::LiveStreamManager& _liveStreamManager;
        httplib::Server _server;
        std::thread _serverThread;
    };
}