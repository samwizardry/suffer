// decl
#include <suffer/renderer/Renderer2D.h>

// std
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

// deps
#include <nvrhi/utils.h>
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/core/math/Math.h>
#include <suffer/renderer/DebugRenderer.h>
#include <suffer/renderer/RenderView.h>
#include <suffer/renderer/ShaderFactory.h>

// target
#include "Constants.h"

namespace suffer::renderer {

Renderer2D::Renderer2D(nvrhi::IDevice& device)
    : m_device{ &device }
{
}

Renderer2D::~Renderer2D()
{
    m_ib = nullptr;
    m_vb = nullptr;

    m_bs = nullptr;

    m_perObjectCb = nullptr;
    m_perFrameCb = nullptr;

    m_pso = nullptr;
    m_bl = nullptr;
    m_il = nullptr;

    m_sceneFramebuffer = nullptr;
    m_sceneDepth = nullptr;
    m_sceneColor = nullptr;

    m_commandList = nullptr;
}

core::Scope<Renderer2D> Renderer2D::create(nvrhi::IDevice& device,
    ShaderFactory& shaderFactory, std::uint32_t width, std::uint32_t height, nvrhi::Format colorFormat)
{
    core::Scope<Renderer2D> renderer2D{ new Renderer2D{ device } };
    if (!renderer2D->init(shaderFactory, width, height, colorFormat))
    {
        return nullptr;
    }
    return renderer2D;
}

bool Renderer2D::init(ShaderFactory& shaderFactory, std::uint32_t width, std::uint32_t height, nvrhi::Format colorFormat)
{
    m_commandList = m_device->createCommandList();
    if (!m_commandList)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "createCommandList failed.");
        return false;
    }

    if (!createRenderTargets(width, height, colorFormat))
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "createRenderTargets failed.");
        return false;
    }

    // Create input layout
    const std::array<nvrhi::VertexAttributeDesc, 2> ilDesc{
        nvrhi::VertexAttributeDesc{}
            .setName("POSITION")
            .setFormat(nvrhi::Format::RGB32_FLOAT)
            .setOffset(offsetof(Vertex, position))
            .setElementStride(sizeof(Vertex)),
        nvrhi::VertexAttributeDesc{}
            .setName("COLOR")
            .setFormat(nvrhi::Format::RGBA32_FLOAT)
            .setOffset(offsetof(Vertex, color))
            .setElementStride(sizeof(Vertex))
    };

    m_il = m_device->createInputLayout(ilDesc.data(), static_cast<std::uint32_t>(ilDesc.size()), nullptr);
    if (!m_il)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Input layout creation failed.");
        return false;
    }

    // Create binding layout
    const nvrhi::BindingLayoutDesc blDesc{ nvrhi::BindingLayoutDesc()
        .setVisibility(nvrhi::ShaderType::All)
        .addItem(nvrhi::BindingLayoutItem::VolatileConstantBuffer(0))
        .addItem(nvrhi::BindingLayoutItem::VolatileConstantBuffer(1))
    };

    m_bl = m_device->createBindingLayout(blDesc);
    if (!m_bl)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Binding layout creation failed.");
        return false;
    }

    // Create shaders
    const nvrhi::ShaderHandle colorVS{ shaderFactory.getOrLoad("color_vs.hlsl", "main", nvrhi::ShaderType::Vertex) };
    if (!colorVS)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Could not get '{}' shader.", "color_vs.hlsl");
        return false;
    }

    const nvrhi::ShaderHandle colorPS{ shaderFactory.getOrLoad("color_ps.hlsl", "main", nvrhi::ShaderType::Pixel) };
    if (!colorPS)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Could not get '{}' shader.", "color_ps.hlsl");
        return false;
    }

    // Create graphics pipeline
    nvrhi::GraphicsPipelineDesc psoDesc;
    psoDesc
        .setVertexShader(colorVS)
        .setPixelShader(colorPS)
        .setInputLayout(m_il)
        .addBindingLayout(m_bl);

    psoDesc.renderState.rasterState
        .setFrontCounterClockwise(true)
        .setCullBack();

    psoDesc.renderState.depthStencilState
        .enableDepthTest()
        .enableDepthWrite()
        .setDepthFunc(nvrhi::ComparisonFunc::GreaterOrEqual);

    m_pso = m_device->createGraphicsPipeline(psoDesc, m_sceneFramebuffer->getFramebufferInfo());
    if (!m_pso)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Graphics pipeline creation failed.");
        return false;
    }

    // Create constant buffers
    m_perFrameCb = m_device->createBuffer(nvrhi::BufferDesc{}
        .setByteSize(sizeof(PerFrameData))
        .setIsConstantBuffer(true)
        .setIsVolatile(true)
        .setMaxVersions(16)
        .setDebugName("PerFrame Constant Buffer"));

    if (!m_perFrameCb)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Per frame constant buffer failed.");
        return false;
    }

    m_perObjectCb = m_device->createBuffer(nvrhi::BufferDesc{}
        .setByteSize(sizeof(PerObjectData))
        .setIsConstantBuffer(true)
        .setIsVolatile(true)
        .setMaxVersions(16)
        .setDebugName("PerObject Constant Buffer"));

    if (!m_perObjectCb)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Per object constant buffer failed.");
        return false;
    }

    // Create binding set
    const nvrhi::BindingSetDesc bsDesc{ nvrhi::BindingSetDesc{}
        .addItem(nvrhi::BindingSetItem::ConstantBuffer(0, m_perFrameCb))
        .addItem(nvrhi::BindingSetItem::ConstantBuffer(1, m_perObjectCb))
    };

    m_bs = m_device->createBindingSet(bsDesc, m_bl);
    if (!m_bs)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Binding set creation failed.");
        return false;
    }

    // Create vertex buffer
    std::vector<Vertex> vertexData{
        Vertex{
            .position = math::float3{ -0.5f, -0.5f, 0.0f, },
            .color = math::float4{ 1.0f, 0.0f, 0.0f, 1.0f } }, // bottom left
        Vertex{
            .position = math::float3{ -0.5f,  0.5f, 0.0f, },
            .color = math::float4{ 0.0f, 1.0f, 0.0f, 1.0f } }, // top left
        Vertex{
            .position = math::float3{ 0.5f,  0.5f, 0.0f, },
            .color = math::float4{ 0.0f, 0.0f, 1.0f, 1.0f } }, // top right
        Vertex{
            .position = math::float3{ 0.5f, -0.5f, 0.0f, },
            .color = math::float4{ 1.0f, 1.0f, 1.0f, 1.0f } }, // bottom right
    };

    const nvrhi::BufferDesc vbDesc{ nvrhi::BufferDesc{}
        .setByteSize(sizeof(Vertex) * vertexData.size())
        .setIsVertexBuffer(true)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::VertexBuffer)
        .setDebugName("Vertex Buffer")
    };

    m_vb = m_device->createBuffer(vbDesc);
    if (!m_vb)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Vertex buffer creation failed.");
        return false;
    }

    m_vbBinding = nvrhi::VertexBufferBinding{}.setBuffer(m_vb);

    // Create index buffer
    constexpr std::array<std::uint16_t, 6> indexData{
        0, 3, 2,
        0, 2, 1
    };

    const nvrhi::BufferDesc ibDesc{ nvrhi::BufferDesc{}
        .setByteSize(sizeof(std::uint16_t) * indexData.size())
        .setIsIndexBuffer(true)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::IndexBuffer)
        .setDebugName("Index Buffer")
    };

    m_ib = m_device->createBuffer(ibDesc);
    if (!m_ib)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Index buffer creation failed.");
        return false;
    }

    m_ibBinding = nvrhi::IndexBufferBinding{}
        .setBuffer(m_ib)
        .setFormat(nvrhi::Format::R16_UINT);

    m_drawArguments = {
        nvrhi::DrawArguments{}.setVertexCount(static_cast<std::uint32_t>(indexData.size()))
    };

    // Fill in resources
    m_commandList->open();
    m_commandList->writeBuffer(m_vb, vertexData.data(), sizeof(Vertex) * vertexData.size());
    m_commandList->writeBuffer(m_ib, indexData.data(), sizeof(std::uint16_t) * indexData.size());
    m_commandList->close();

    m_device->executeCommandList(m_commandList);

    return true;
}

bool Renderer2D::createRenderTargets(std::uint32_t width, std::uint32_t height, nvrhi::Format colorFormat)
{
    if (width == 0 || height == 0)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Cannot create render targets with ({}, {})", width, height);
        return false;
    }

    m_sceneFramebuffer = nullptr;
    m_sceneDepth = nullptr;
    m_sceneColor = nullptr;

    bool result = true;

    const nvrhi::TextureDesc colorDesc{ nvrhi::TextureDesc{}
        .setWidth(width)
        .setHeight(height)
        .setFormat(colorFormat)
        .setIsRenderTarget(true)
        .setClearValue(m_clearColor)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::RenderTarget)
        .setDebugName("Scene Color Texture")
    };

    m_sceneColor = m_device->createTexture(colorDesc);
    result = m_sceneColor != nullptr;
    if (!result)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Scene color texture creation failed.");
        return result;
    }

    const nvrhi::TextureDesc depthDesc{ nvrhi::TextureDesc{}
        .setWidth(width)
        .setHeight(height)
        .setFormat(nvrhi::Format::D32)
        .setIsRenderTarget(true)
        .setIsTypeless(true)
        .setClearValue(nvrhi::Color{0.0f})
        .enableAutomaticStateTracking(nvrhi::ResourceStates::DepthWrite)
        .setDebugName("Scene Depth Texture")
    };

    m_sceneDepth = m_device->createTexture(depthDesc);
    result = m_sceneDepth != nullptr;
    if (!result)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Scene depth texture creation failed.");
        m_sceneColor = nullptr;
        return result;
    }

    m_sceneFramebuffer = m_device->createFramebuffer(nvrhi::FramebufferDesc{}
        .addColorAttachment(m_sceneColor)
        .setDepthAttachment(m_sceneDepth));

    result = m_sceneFramebuffer != nullptr;
    if (!result)
    {
        SUFFER_LOG_ERROR(Renderer2DLogCategory, "Scene framebuffer creation failed.");
        m_sceneDepth = nullptr;
        m_sceneColor = nullptr;
        return result;
    }

    m_viewportState = nvrhi::ViewportState{}
        .addViewportAndScissorRect(
            nvrhi::Viewport{ static_cast<float>(width), static_cast<float>(height) });

    return result;
}

void Renderer2D::beginScene(const RenderView& view)
{
    m_commandList->open();

    nvrhi::utils::ClearColorAttachment(m_commandList, m_sceneFramebuffer, 0, m_clearColor);
    nvrhi::utils::ClearDepthStencilAttachment(m_commandList, m_sceneFramebuffer, 0.0f, 0);

    PerFrameData perFrameData{ .viewProj = view.viewProj };
    m_commandList->writeBuffer(m_perFrameCb, &perFrameData, sizeof(PerFrameData));
}

void Renderer2D::endScene(nvrhi::ITexture* backBuffer)
{
    m_commandList->copyTexture(
        backBuffer,
        nvrhi::TextureSlice{},
        m_sceneColor,
        nvrhi::TextureSlice{});

    m_commandList->close();
    m_device->executeCommandList(m_commandList);
}

void Renderer2D::renderDebug(DebugRenderer& debugRenderer, const RenderView& view)
{
    debugRenderer.render(*m_commandList, *m_sceneFramebuffer, m_viewportState, view);
}

void SUFFER_MATH_CALLCONV Renderer2D::drawQuad(math::fvec color, math::fmat transform)
{
    PerObjectData perObjData;
    math::storeFloat4x4(&perObjData.model, transform);

    m_commandList->writeBuffer(m_perObjectCb, &perObjData, sizeof(PerObjectData));

    auto graphicsState = nvrhi::GraphicsState{}
        .setPipeline(m_pso)
        .setFramebuffer(m_sceneFramebuffer)
        .setViewport(m_viewportState)
        .addBindingSet(m_bs)
        .addVertexBuffer(m_vbBinding)
        .setIndexBuffer(m_ibBinding);

    m_commandList->setGraphicsState(graphicsState);

    m_commandList->drawIndexed(m_drawArguments);
}

}
