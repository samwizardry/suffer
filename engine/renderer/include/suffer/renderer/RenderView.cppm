export module suffer.renderer.renderview;

export import suffer.core.math;

export namespace suffer::renderer {

struct RenderView
{
    math::float4x4 view{};
    math::float4x4 proj{};
    math::float4x4 viewProj{};
    math::float3 position{};
};

}
