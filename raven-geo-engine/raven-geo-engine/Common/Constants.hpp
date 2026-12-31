#pragma once
#include <cstdint>

namespace Constants
{
    namespace Network 
    {
        inline constexpr char DEFAULT_HOST[] = "127.0.0.1";
        inline constexpr int LTS_SOCKET_PORT = 18080;
        inline constexpr int RECONNECT_DELAY_SECONDS = 2;
        inline constexpr int RECONNECT_DELAY_MS = 2000;
        inline constexpr char DELIMITER = '\n';
    }

    namespace LtsRequest
    {
        inline constexpr char TYPE_KEY[] = "type";
        inline constexpr char DRONE_ID_KEY[] = "droneId";
        inline constexpr char LIVE_STREAM[] = "liveStream";
        inline constexpr char GET_FRAME[] = "getFrame";
    }

    // the engine HTTP server: pixel rays for clients, device changes from uav-manager
    namespace EngineHttpServer
    {
        inline constexpr char HOST[] = "127.0.0.1";
        inline constexpr int PORT = 18090;
        inline constexpr char RAY_ROUTE[] = "/api/engine/v1/ray";
        inline constexpr char DEVICES_CHANGED_ROUTE[] = "/api/engine/v1/devices/changed";
        inline constexpr char JSON_CONTENT_TYPE[] = "application/json";

        inline constexpr int STATUS_OK = 200;
        inline constexpr int STATUS_BAD_REQUEST = 400;
        inline constexpr int STATUS_INTERNAL_ERROR = 500;
    }

    // the engine asks uav-manager which drones exist
    namespace UavManager
    {
        inline constexpr char DEVICES_ROUTE[] = "/devices";
        inline constexpr char WEBHOOKS_ROUTE[] = "/webhooks";
        inline constexpr char WEBHOOK_URL_KEY[] = "url";
        inline constexpr int REQUEST_TIMEOUT_SECONDS = 5;
        inline constexpr int STATUS_OK = 200;
        inline constexpr int STATUS_NO_CONTENT = 204;
    }

    // fields of a device in the GET /devices answer
    namespace DeviceJsonKeys
    {
        inline constexpr char ID[] = "id";
        inline constexpr char STATE[] = "state";
        inline constexpr char CHANNELS[] = "channels";
        inline constexpr char TYPE[] = "type";

        inline constexpr char STATE_ACTIVE[] = "ACTIVE";
        inline constexpr char CHANNEL_TYPE_TELEMETRY[] = "TELEMETRY";
    }

    namespace RayRequestJsonKeys
    {
        // the telemetry block uses the same keys as TelemetryJsonKeys
        inline constexpr char TELEMETRY[] = "telemetry";
        inline constexpr char PIXEL[] = "pixel";

        inline constexpr char SELECTED_PIXEL_X[] = "selectedPixelX";
        inline constexpr char SELECTED_PIXEL_Y[] = "selectedPixelY";
        inline constexpr char IMAGE_WIDTH_PIXELS[] = "imageWidthPixels";
        inline constexpr char IMAGE_HEIGHT_PIXELS[] = "imageHeightPixels";
    }

    namespace RayResponseJsonKeys
    {
        inline constexpr char RAY[] = "ray";
        inline constexpr char ORIGIN[] = "origin";
        inline constexpr char DIRECTION[] = "direction";
        inline constexpr char HIT_STATUS[] = "hitStatus";
        inline constexpr char HIT[] = "hit";

        inline constexpr char LATITUDE[] = "latitude";
        inline constexpr char LONGITUDE[] = "longitude";
        inline constexpr char ALTITUDE_METERS[] = "altitudeMeters";
        inline constexpr char SLANT_RANGE_METERS[] = "slantRangeMeters";

        inline constexpr char NORTH[] = "north";
        inline constexpr char EAST[] = "east";
        inline constexpr char DOWN[] = "down";

        // values of hitStatus
        inline constexpr char STATUS_HIT[] = "Hit";
        inline constexpr char STATUS_MISS[] = "Miss";
        inline constexpr char STATUS_NO_TERRAIN_DATA[] = "NoTerrainData";

        // body of a 400 answer. not named ERROR - windows.h has a macro with that name
        inline constexpr char ERROR_MESSAGE[] = "error";
        inline constexpr char MISSING_FIELDS[] = "missingFields";
    }

    namespace RayHttpErrors
    {
        inline constexpr char INVALID_JSON[] = "The body is not valid JSON";
        inline constexpr char IMAGE_SIZE_INVALID[] = "Image width and height must be bigger than 0";
        inline constexpr char PIXEL_OUTSIDE_IMAGE[] = "The selected pixel is outside the image";
        inline constexpr char TELEMETRY_FIELDS_MISSING[] = "Telemetry fields needed for the ray are missing";
    }

    namespace Logs 
    {
        inline constexpr char ENGINE_STARTING[] = "Starting raven-geo-engine...";
        inline constexpr char ENGINE_STOPPING[] = "Stopping raven-geo-engine...";
        inline constexpr char ATTEMPTING_CONNECT[] = "Connecting to LTS at {}:{}...";
        inline constexpr char CONNECTED_SUCCESS[] = "Connected to LTS successfully!";
        inline constexpr char CONNECT_FAILED[] = "Connection failed. Retrying in 2000 ms...";
        inline constexpr char CONNECTION_LOST[] = "Connection lost with LTS. Attempting to reconnect...";
        inline constexpr char PARSE_ERROR[] = "Failed to parse telemetry JSON: {}";
        inline constexpr char RUNNING_WAITING[] = "Running... Press ENTER to exit.";
        inline constexpr char SUBSCRIBE_SENT[] = "Asked LTS for the live stream of drone {}";
        inline constexpr char SUBSCRIBE_FAILED[] = "Could not send the live stream request to LTS. Retrying...";
		inline constexpr char CALC_Z_POINT_WARNING[] = "The ray is pointing upwards / above the horizon (negative z direction): Ray: {}";
		inline constexpr char DRONE_BELOW_GROUND_WARNING[] = "The drone is below the ground level. Drone altitude: {:.2f} m, ground altitude: {:.2f} m";
		inline constexpr char TILE_LOADED[] = "Loaded terrain tile: {}";
		inline constexpr char TILE_LOAD_FAILED[] = "Failed to load terrain tile: {}, skipped.";
		inline constexpr char TILES_LOADED_SUMMARY[] = "Loaded {} of {} terrain tiles.";
		inline constexpr char NO_TILES_LOADED[] = "No terrain tiles were loaded - every frame will have no ground height. Check the tile paths.";
		inline constexpr char TILE_PATH_ENV_MISSING[] = "Environment variable {} is not set - that tile is skipped.";
		inline constexpr char DOTENV_LOADED[] = "Loaded settings from {}";
		inline constexpr char DOTENV_NOT_FOUND[] = "No {} file in the working folder - using the system environment only.";
		inline constexpr char RAY_MARCH_STUCK[] = "  ray march stuck: cell exit {:.3f} m is not past the current distance {:.3f} m - giving up as a miss";
		inline constexpr char HTTP_SERVER_LISTENING[] = "Engine HTTP server listening on http://{}:{}";
		inline constexpr char HTTP_SERVER_BIND_FAILED[] = "Engine HTTP server could not take {}:{} - is another engine already running?";
		inline constexpr char HTTP_RAY_ANSWERED[] = "  PIXEL    ({:.0f}, {:.0f}) -> {}";
		inline constexpr char HTTP_RAY_BAD_REQUEST[] = "  PIXEL    bad request: {}";
		inline constexpr char DEVICES_CHANGED_RECEIVED[] = "uav-manager says the devices changed, syncing the live drones";
		inline constexpr char DEVICES_CHANGED_SYNC_FAILED[] = "Could not sync after the devices changed, the live drones stay as they were";
		inline constexpr char UAV_MANAGER_URL_MISSING[] = "Environment variable {} is not set - add it to the .env file, e.g. {}=http://localhost:3000";
		inline constexpr char ENGINE_URL_MISSING[] = "Environment variable {} is not set - add it to the .env file, e.g. {}=http://localhost:18090";
		inline constexpr char WEBHOOK_REGISTERED[] = "Registered at uav-manager, it will report device changes to {}";
		inline constexpr char WEBHOOK_REGISTER_FAILED[] = "Could not register {} at uav-manager ({}), device changes will not reach the engine";
		inline constexpr char UAV_MANAGER_NO_ANSWER[] = "uav-manager at {} did not answer: {}";
		inline constexpr char UAV_MANAGER_BAD_STATUS[] = "uav-manager answered status {} instead of 200";
		inline constexpr char UAV_MANAGER_BAD_JSON[] = "Could not read the devices list from uav-manager: {}";
		inline constexpr char UAV_MANAGER_DRONES_FOUND[] = "uav-manager has {} live drones: [{}]";
		inline constexpr char LIVE_DRONE_STARTED[] = "Live stream started for drone {}";
		inline constexpr char LIVE_DRONE_STOPPED[] = "Live stream stopped for drone {} - uav-manager no longer lists it";
		// one line per live frame - two drones log at the same time, so a frame must not be split over lines
		inline constexpr char LIVE_FRAME_HIT[] = "{} #{} | drone {:.6f}, {:.6f} alt {:.1f} m | HIT {:.6f}, {:.6f} ground {:.1f} m | range {:.0f} m | {:.1f} m from frame center";
		inline constexpr char LIVE_FRAME_HIT_NO_FRAME_CENTER[] = "{} #{} | drone {:.6f}, {:.6f} alt {:.1f} m | HIT {:.6f}, {:.6f} ground {:.1f} m | range {:.0f} m | no frame center to compare";
		inline constexpr char LIVE_FRAME_MISS[] = "{} #{} | drone {:.6f}, {:.6f} alt {:.1f} m | MISS the ray points up or stays above the terrain for {:.0f} m";
		inline constexpr char LIVE_FRAME_NO_TERRAIN_DATA[] = "{} #{} | drone {:.6f}, {:.6f} alt {:.1f} m | NO DATA the ray left the loaded DSM tiles before reaching the ground";
		inline constexpr char LIVE_FRAME_SKIPPED[] = "{} #{} | SKIPPED missing telemetry fields: [{}]";
    }

    namespace TelemetryJsonKeys 
    {
        inline constexpr char SENSOR_LATITUDE[] = "SensorLatitude";
        inline constexpr char SENSOR_LONGITUDE[] = "SensorLongitude";
        inline constexpr char SENSOR_ALTITUDE_METERS[] = "SensorAltitudeMeters";
        inline constexpr char PLATFORM_HEADING_DEG[] = "PlatformHeadingDeg";
        inline constexpr char PLATFORM_PITCH_DEG[] = "PlatformPitchDeg";
        inline constexpr char PLATFORM_ROLL_DEG[] = "PlatformRollDeg";
        inline constexpr char GIMBAL_AZIMUTH_DEG[] = "GimbalAzimuthDeg";
        inline constexpr char GIMBAL_ELEVATION_DEG[] = "GimbalElevationDeg";
		inline constexpr char FRAME_CENTER_LATITUDE[] = "FrameCenterLatitude"; 
		inline constexpr char FRAME_CENTER_LONGITUDE[] = "FrameCenterLongitude";
		inline constexpr char FRAME_CENTER_ELEVATION[] = "FrameCenterElevation";
		inline constexpr char HORIZONTAL_FOV_DEG[] = "HorizontalFovDeg";
		inline constexpr char VERTICAL_FOV_DEG[] = "VerticalFovDeg";
    }

    namespace Math 
    {
        inline constexpr double SEMICIRCLE_DEGREES = 180.0;
		inline constexpr double EARTH_RADIUS_M = 6371000.0;
    }

    namespace DotEnv
    {
        inline constexpr char FILE_NAME[] = ".env";

        inline constexpr char UAV_MANAGER_URL_ENV_VAR[] = "RAVEN_UAV_MANAGER_URL";
        inline constexpr char ENGINE_URL_ENV_VAR[] = "RAVEN_ENGINE_URL";
    }

    namespace GeoTiff
    {
        // tag holding the size of one cell: [lon size, lat size, 0] in degrees
        inline constexpr uint32_t CELL_SIZE_TAG = 33550;
        // tag tying cell [0][0] to a place on earth: [col, row, 0, lon, lat, 0]
        inline constexpr uint32_t CORNER_TAG = 33922;
        // tag holding the geo keys: 4 header numbers, then 4 numbers per key [id, location, count, value]
        inline constexpr uint32_t GEO_KEYS_TAG = 34735;

        // where each value sits inside the tag arrays
        inline constexpr int CELL_SIZE_LON_INDEX = 0;
        inline constexpr int CELL_SIZE_LAT_INDEX = 1;
        inline constexpr int CORNER_LON_INDEX = 3;
        inline constexpr int CORNER_LAT_INDEX = 4;

        // fewer values than this means the tag is broken - reading the indexes above would overflow
        inline constexpr uint32_t CELL_SIZE_MIN_COUNT = 2;
        inline constexpr uint32_t CORNER_MIN_COUNT = 5;

        inline constexpr uint32_t GEO_KEY_SIZE = 4;
        inline constexpr uint32_t GEO_KEY_VALUE_INDEX = 3;
        // this key says what the CORNER_TAG place is: 1 = the corner of cell [0][0], 2 = its center
        inline constexpr uint16_t RASTER_TYPE_KEY = 1025;
        inline constexpr uint16_t RASTER_TYPE_CELL_CENTER = 2;

        // the heights are read straight into a float grid, so every value must be a 32 bit float
        inline constexpr uint16_t HEIGHT_BITS_PER_SAMPLE = 32;

        // one environment variable per DSM tile, each holding the full path of its .tif file
        //kept out of the code because the paths are different on every machine.
        inline constexpr const char* TILE_PATH_ENV_VARS[] =
        {
            "RAVEN_DSM_TILE_CHEYENNE",
            "RAVEN_DSM_TILE_FLORIDA",
            "RAVEN_DSM_TILE_NORTH_CAROLINA",
        };

        inline constexpr uint16_t BLOCK_SIZE = 16;
    }

    namespace RayMarching
    {
       
        inline constexpr double MAX_RAY_DISTANCE_METERS = 10000.0;

        inline constexpr double NEXT_CELL_NUDGE_METERS = 0.01;

        inline constexpr double HIT_AT_DRONE_METERS = 0.0;
    }
}