#pragma once

// deps
#include <suffer/core/Math.h>

namespace suffer::simulation {

struct Transform
{
    math::float3 position{};
    math::float4 rotation{};
    math::float3 scale{};
};

struct WorldTransform
{
    math::float4x4 transform{ math::Identity };
};

}
