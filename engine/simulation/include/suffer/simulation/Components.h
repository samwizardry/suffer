#pragma once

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
    math::float4x4 transform{};
};

struct CameraComponent
{
    float fovY{ math::toRadians(70.f) }; // Angle around the y-axis, in radians.
    float aspectRatio{ 16.f / 9.f };
    float nearZ{ .1f };
    float farZ{ 1000.f };
    float orthoSize{ 10.f };
    bool isOrtho{ false };
    bool isPrimary{ false };
};

struct CameraMatricesComponent
{
    math::float4x4 view{};
    math::float4x4 proj{};
    math::float4x4 viewProj{};
};

} // namespace suffer::simulation
