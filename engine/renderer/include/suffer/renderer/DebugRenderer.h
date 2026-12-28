#pragma once

// std
#include <cstdint>
#include <vector>

// deps
#include <nvrhi/nvrhi.h>
#include <suffer/core/Core.h>
#include <suffer/core/math/MathTypes.h>
#include <suffer/renderer/RenderView.h>
#include <suffer/renderer/ShaderFactory.h>

namespace suffer::renderer {

[[nodiscard]] constexpr std::uint32_t packColorRgba8(
    std::uint8_t r, std::uint8_t g, std::uint8_t b, std::uint8_t a = 255u) noexcept
{
    return static_cast<std::uint32_t>(r)
        | (static_cast<std::uint32_t>(g) << 8u)
        | (static_cast<std::uint32_t>(b) << 16u)
        | (static_cast<std::uint32_t>(a) << 24u);
}

namespace DebugColors {
inline constexpr std::uint32_t White = packColorRgba8(255, 255, 255);
inline constexpr std::uint32_t Gray = packColorRgba8(128, 128, 128);
inline constexpr std::uint32_t Red = packColorRgba8(255, 64, 64);
inline constexpr std::uint32_t Green = packColorRgba8(64, 255, 64);
inline constexpr std::uint32_t Blue = packColorRgba8(64, 128, 255);
inline constexpr std::uint32_t Yellow = packColorRgba8(255, 224, 64);
} // namespace DebugColors

class DebugRenderer
{
private:
    struct DebugVertex
    {
        math::float3 position{};
        std::uint32_t colorRgba8{ DebugColors::White };
    };
    static_assert(sizeof(DebugVertex) == 16);

    struct PerFrameData
    {
        math::float4x4 viewProj{};
    };

private:
    nvrhi::IDevice* m_device{ nullptr };

    nvrhi::ShaderHandle m_vs;
    nvrhi::ShaderHandle m_ps;
    nvrhi::InputLayoutHandle m_il;
    nvrhi::BindingLayoutHandle m_bl;
    nvrhi::BufferHandle m_perFrameCb;
    nvrhi::BindingSetHandle m_bs;

    nvrhi::FramebufferInfo m_cachedFbInfo{};
    bool m_hasCachedFbInfo{ false };
    nvrhi::GraphicsPipelineHandle m_psoDepth;
    nvrhi::GraphicsPipelineHandle m_psoOverlay;

    nvrhi::BufferHandle m_vertexBuffer;
    std::size_t m_vertexCapacity{ 0 };

    std::vector<DebugVertex> m_depthVertices;
    std::vector<DebugVertex> m_overlayVertices;
    std::vector<DebugVertex> m_uploadScratch;

public:
    [[nodiscard]] static core::Scope<DebugRenderer> create(
        nvrhi::IDevice& device,
        ShaderFactory& shaderFactory);

    ~DebugRenderer();

    DebugRenderer(const DebugRenderer&) = delete;
    DebugRenderer& operator=(const DebugRenderer&) = delete;
    DebugRenderer(DebugRenderer&&) = delete;
    DebugRenderer& operator=(DebugRenderer&&) = delete;

    void drawLine(const math::float3& a, const math::float3& b, std::uint32_t rgba8, bool depthTested = true);
    void SUFFER_MATH_CALLCONV drawLine(math::fvec a, math::fvec b, std::uint32_t rgba8, bool depthTested = true);
    void drawBox(const math::float3& minBounds, const math::float3& maxBounds, std::uint32_t rgba8, bool depthTested = true);
    void SUFFER_MATH_CALLCONV drawAxes(math::fmat transform, float length = 1.0f, bool depthTested = true);
    void drawGrid(float halfExtent, float step, std::uint32_t rgba8, float y = 0.0f, bool depthTested = true);

    void render(
        nvrhi::ICommandList& commandList,
        nvrhi::IFramebuffer& framebuffer,
        const nvrhi::ViewportState& viewport,
        const RenderView& view);

    void clear() noexcept;

private:
    explicit DebugRenderer(nvrhi::IDevice& device);

    [[nodiscard]] bool init(ShaderFactory& shaderFactory);
    [[nodiscard]] bool ensurePipelines(const nvrhi::FramebufferInfo& fbInfo);
    [[nodiscard]] bool ensureVertexBuffer(std::size_t requiredVertices);
};

}
