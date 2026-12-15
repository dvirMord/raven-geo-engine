#pragma once
#include "Ray.hpp"
#include "RayHitResult.hpp"

namespace Models
{
    struct RayResponseRo
    {
        Ray ray;
        RayHitResult hitResult;
    };
}
