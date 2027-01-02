#pragma once

// deps
#include <suffer/core/math/MathTypes.h>

namespace suffer::client {

struct CameraComponent
{
    float fovY{ math::toRadians(70.f) }; // Angle around the y-axis, in radians.
    float nearZ{ .1f };
    float farZ{ 1000.f };
    float orthoSize{ 10.f };
    bool isOrtho{ false };
};

struct CameraMatricesComponent
{
    math::float4x4 view{ math::Identity4x4 };
    math::float4x4 proj{ math::Identity4x4 };
    math::float4x4 viewProj{ math::Identity4x4 };
};

struct PrimaryCameraTagComponent {};

struct InterpolatedTransformComponent
{
    math::float3 position{ .0f, .0f, .0f };
    math::float4 rotation{ .0f, .0f, .0f, 1.f };
    math::float3 scale{ 1.f, 1.f, 1.f };
    math::float4x4 worldMatrix{ math::Identity4x4 };
};

}
