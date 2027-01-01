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
    bool isPrimary{ false };
};

struct CameraMatricesComponent
{
    math::float4x4 view{ math::Identity4x4 };
    math::float4x4 proj{ math::Identity4x4 };
    math::float4x4 viewProj{ math::Identity4x4 };
};

}
