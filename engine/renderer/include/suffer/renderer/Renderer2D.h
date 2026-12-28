#pragma once

// std
#include <cstdint>

// deps
#include <nvrhi/nvrhi.h>
#include <suffer/core/Core.h>
#include <suffer/core/math/MathTypes.h>
#include <suffer/renderer/RenderView.h>
#include <suffer/renderer/ShaderFactory.h>

namespace suffer::renderer {

class DebugRenderer;

class Renderer2D
{
private:
    struct Vertex
    {
        math::float3 position{};
        math::float4 color{};
    };

    struct PerFrameData
    {
        math::float4x4 viewProj{};
    };

    struct PerObjectData
    {
        math::float4x4 model{};
    };

private:
    nvrhi::IDevice* m_device;

    nvrhi::CommandListHandle m_commandList;

    nvrhi::TextureHandle m_sceneColor;
    nvrhi::TextureHandle m_sceneDepth;
    nvrhi::FramebufferHandle m_sceneFramebuffer;

    nvrhi::InputLayoutHandle m_il;
    nvrhi::BindingLayoutHandle m_bl;
    nvrhi::GraphicsPipelineHandle m_pso;

    nvrhi::BufferHandle m_perFrameCb;
    nvrhi::BufferHandle m_perObjectCb;

    nvrhi::BindingSetHandle m_bs;

    nvrhi::BufferHandle m_vb;
    nvrhi::BufferHandle m_ib;

    nvrhi::VertexBufferBinding m_vbBinding;
    nvrhi::IndexBufferBinding m_ibBinding;

    nvrhi::ViewportState m_viewportState;
    nvrhi::DrawArguments m_drawArguments;

    nvrhi::Color m_clearColor{ 0.15f, 0.15f, 0.15f, 1.0f };

public:
    [[nodiscard]] static core::Scope<Renderer2D> create(nvrhi::IDevice& device,
        ShaderFactory& shaderFactory,
        std::uint32_t width, std::uint32_t height, nvrhi::Format colorFormat);

    ~Renderer2D();

    Renderer2D(const Renderer2D&) = delete;
    Renderer2D& operator=(const Renderer2D&) = delete;
    Renderer2D(Renderer2D&&) = delete;
    Renderer2D& operator=(Renderer2D&&) = delete;

    [[nodiscard]] bool createRenderTargets(std::uint32_t width, std::uint32_t height, nvrhi::Format colorFormat);

    void beginScene(const RenderView& view);
    void endScene(nvrhi::ITexture* backBuffer);

    void renderDebug(DebugRenderer& debugRenderer, const RenderView& view);

    void SUFFER_MATH_CALLCONV drawQuad(math::fvec color, math::fmat transform);

private:
    explicit Renderer2D(nvrhi::IDevice& device);

    [[nodiscard]] bool init(ShaderFactory& shaderFactory,
        std::uint32_t width, std::uint32_t height, nvrhi::Format colorFormat);
};

} // namespace suffer::renderer
