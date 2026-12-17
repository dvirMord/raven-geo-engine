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
#include "../Network/UavManagerClient.hpp"

namespace Live
{
    class LiveStreamManager
    {
    public:
        LiveStreamManager(Math::IGeoCalculator& calculator, const RayMarching::IRayMarching& rayMarcher,
            Network::UavManagerClient& uavManagerClient);
        ~LiveStreamManager();

        // false when uav-manager gave no drone list, the receivers stay as they were
        bool syncWithUavManager();
        void stopAll();

    private:
        // call only while holding _receiversMutex
        void syncDrones(const std::vector<std::string>& droneIds);
        void startReceiver(const std::string& droneId);
        void handleFrame(const std::string& droneId, std::uint64_t frameNumber, const Models::TelemetryFrame& frame);

        Math::IGeoCalculator& _calculator;
        const RayMarching::IRayMarching& _rayMarcher;
        Network::UavManagerClient& _uavManagerClient;

        std::map<std::string, std::unique_ptr<Network::ITelemetryReceiver>> _receiversByDroneId;
        std::mutex _receiversMutex;
    };
}
