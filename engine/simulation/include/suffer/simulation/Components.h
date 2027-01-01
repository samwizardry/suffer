#pragma once

// std
#include <string>

// deps
#include <suffer/core/Uuid.h>
#include <suffer/core/math/MathTypes.h>

namespace suffer::simulation {

struct EntityUuidComponent
{
    core::Uuid uuid{};
};

struct NameComponent
{
    std::string name{};
};

struct DestroyPendingTag {};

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

struct PreviousTransformComponent
{
    math::float3 position{ .0f, .0f, .0f };
    math::float4 rotation{ .0f, .0f, .0f, 1.f };
    math::float3 scale{ 1.f, 1.f, 1.f };
};

}
