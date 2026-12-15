#pragma once
#include <nlohmann/json.hpp>
#include "../Models/TelemetryFrame.hpp"

namespace Network
{
    Models::TelemetryFrame parseTelemetryFrame(const nlohmann::json& telemetryJson);
}
