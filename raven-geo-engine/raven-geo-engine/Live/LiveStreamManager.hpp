#pragma once
#include <cstdint>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "../Math/IGeoCalculator.hpp"
#include "../RayMarching/IRayMarching.hpp"
#include "../Network/ITelemetryReceiver.hpp"

namespace Live
{
    class LiveStreamManager
    {
    public:
        LiveStreamManager(Math::IGeoCalculator& calculator, const RayMarching::IRayMarching& rayMarcher);
        ~LiveStreamManager();

        void syncDrones(const std::vector<std::string>& droneIds);
        void stopAll();

    private:
        void startReceiver(const std::string& droneId);
        void handleFrame(const std::string& droneId, std::uint64_t frameNumber, const Models::TelemetryFrame& frame);

        Math::IGeoCalculator& _calculator;
        const RayMarching::IRayMarching& _rayMarcher;

        std::map<std::string, std::unique_ptr<Network::ITelemetryReceiver>> _receiversByDroneId;
        std::mutex _receiversMutex;
    };
}
