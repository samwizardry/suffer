#pragma once

#include <suffer/core/math/MathTypes.h>

namespace suffer::renderer {

struct RenderView
{
    math::float4x4 view{};
    math::float4x4 proj{};
    math::float4x4 viewProj{};
    math::float3 position{};
};

} // namespace suffer::renderer
