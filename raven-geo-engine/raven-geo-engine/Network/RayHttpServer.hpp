#pragma once
#include <thread>
#include <httplib.h>
#include "../Math/IGeoCalculator.hpp"
#include "../RayMarching/IRayMarching.hpp"

using Models::RayHitResult;

namespace Network
{
    class RayHttpServer
    {
    public:
        RayHttpServer(Math::IGeoCalculator& calculator, const RayMarching::IRayMarching& rayMarcher);
        ~RayHttpServer();          

        // false when the port can't be taken
        bool start();              
        void stop();

    private:
        void handleRayRequest(const httplib::Request& request, httplib::Response& response);

        Math::IGeoCalculator& _calculator;
        const RayMarching::IRayMarching& _rayMarcher;
        httplib::Server _server;
        std::thread _serverThread;
    };
}