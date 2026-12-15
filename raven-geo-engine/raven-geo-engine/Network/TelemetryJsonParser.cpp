#include "TelemetryJsonParser.hpp"
#include <optional>
#include "../Common/Constants.hpp"

namespace Network
{
	Models::TelemetryFrame parseTelemetryFrame(const nlohmann::json& telemetryJson)
	{
		const nlohmann::json& j = telemetryJson;

		Models::TelemetryFrame frame{};
		frame.sensorLatitude = j.value(Constants::TelemetryJsonKeys::SENSOR_LATITUDE, std::optional<double>{});
		frame.sensorLongitude = j.value(Constants::TelemetryJsonKeys::SENSOR_LONGITUDE, std::optional<double>{});
		frame.sensorAltitudeMeters = j.value(Constants::TelemetryJsonKeys::SENSOR_ALTITUDE_METERS, std::optional<double>{});
		frame.platformHeadingDeg = j.value(Constants::TelemetryJsonKeys::PLATFORM_HEADING_DEG, std::optional<double>{});
		frame.platformPitchDeg = j.value(Constants::TelemetryJsonKeys::PLATFORM_PITCH_DEG, std::optional<double>{});
		frame.platformRollDeg = j.value(Constants::TelemetryJsonKeys::PLATFORM_ROLL_DEG, std::optional<double>{});
		frame.gimbalAzimuthDeg = j.value(Constants::TelemetryJsonKeys::GIMBAL_AZIMUTH_DEG, std::optional<double>{});
		frame.gimbalElevationDeg = j.value(Constants::TelemetryJsonKeys::GIMBAL_ELEVATION_DEG, std::optional<double>{});
		frame.frameCenterLatitude = j.value(Constants::TelemetryJsonKeys::FRAME_CENTER_LATITUDE, std::optional<double>{});
		frame.frameCenterLongitude = j.value(Constants::TelemetryJsonKeys::FRAME_CENTER_LONGITUDE, std::optional<double>{});
		frame.frameCenterElevation = j.value(Constants::TelemetryJsonKeys::FRAME_CENTER_ELEVATION, std::optional<double>{});
		frame.horizontalFovDeg = j.value(Constants::TelemetryJsonKeys::HORIZONTAL_FOV_DEG, std::optional<double>{});
		frame.verticalFovDeg = j.value(Constants::TelemetryJsonKeys::VERTICAL_FOV_DEG, std::optional<double>{});

		return frame;
	}
}