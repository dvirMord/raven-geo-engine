#pragma once
#include <optional>
#include <string>
#include <vector>
#include <httplib.h>

namespace Network
{
    class UavManagerClient
    {
    public:
        explicit UavManagerClient(const std::string& uavManagerUrl);
        std::optional<std::vector<std::string>> getActiveDroneIds();

    private:
        std::string _uavManagerUrl;
        httplib::Client _client;
    };
}
