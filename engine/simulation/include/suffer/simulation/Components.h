#pragma once

// deps
#include <suffer/core/math/MathTypes.h>

namespace suffer::simulation {

struct TransformComponent
{
    math::float3 position{ .0f, .0f, .0f };
    math::float4 rotation{ .0f, .0f, .0f, 1.f };
    math::float3 scale{ 1.f, 1.f, 1.f };
};

struct WorldTransformComponent
{
    math::float4x4 transform{ math::Identity4x4 };
};

}
