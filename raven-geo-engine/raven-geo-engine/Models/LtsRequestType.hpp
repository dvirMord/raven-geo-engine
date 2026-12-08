#pragma once
#include "../Common/Constants.hpp"

namespace Models
{
    enum class LtsRequestType
    {
        LiveStream,
        GetFrame
    };

    inline const char* toString(LtsRequestType type)
    {
        switch (type)
        {
        case LtsRequestType::LiveStream:
            return Constants::LtsRequest::LIVE_STREAM;
        case LtsRequestType::GetFrame:
            return Constants::LtsRequest::GET_FRAME;
        }
        return Constants::LtsRequest::LIVE_STREAM;
    }
}
