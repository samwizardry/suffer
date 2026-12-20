// decl
#include "suffer/renderer/Renderer2D.h"

// std
#include <cstdint>
#include <cstddef>
#include <array>
#include <vector>

// deps
#include <suffer/core/Math.h>
#include <suffer/core/MathConvert.h>
#include <suffer/rhi/RHI.h>
#include <nvrhi/utils.h>

// target
#include "suffer/renderer/Camera.h"

namespace suffer::renderer {

Renderer2D::Renderer2D(nvrhi::IDevice& device, const rhi::Shaders& shaders,
    uint32_t width, uint32_t height, nvrhi::Format colorFormat)
    : m_device{ &device }
{
    createRenderTargets(width, height, colorFormat);

    // Create input layout
    std::vector<nvrhi::VertexAttributeDesc> ilDesc{};

    ilDesc.push_back(nvrhi::VertexAttributeDesc{}
        .setName("POSITION")
        .setFormat(nvrhi::Format::RGB32_FLOAT)
        .setOffset(offsetof(Vertex, position))
        .setElementStride(sizeof(Vertex))
    );

    ilDesc.push_back(nvrhi::VertexAttributeDesc{}
        .setName("COLOR")
        .setFormat(nvrhi::Format::RGBA32_FLOAT)
        .setOffset(offsetof(Vertex, color))
        .setElementStride(sizeof(Vertex))
    );

    m_il = m_device->createInputLayout(ilDesc.data(), static_cast<uint32_t>(ilDesc.size()), nullptr);

    // Create binding layout
    const nvrhi::BindingLayoutDesc blDesc{ nvrhi::BindingLayoutDesc()
        .setVisibility(nvrhi::ShaderType::All)
        .addItem(nvrhi::BindingLayoutItem::VolatileConstantBuffer(0))
        .addItem(nvrhi::BindingLayoutItem::VolatileConstantBuffer(1))
    };

    m_bl = m_device->createBindingLayout(blDesc);

    // Create graphics pipeline
    nvrhi::GraphicsPipelineDesc psoDesc;
    psoDesc
        .setVertexShader(shaders.colorVS)
        .setPixelShader(shaders.colorPS)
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

    // Create constant buffers
    m_perFrameCb = m_device->createBuffer(nvrhi::BufferDesc{}
        .setByteSize(sizeof(PerFrameData))
        .setIsConstantBuffer(true)
        .setIsVolatile(true)
        .setMaxVersions(16)
        .setDebugName("PerFrame Constant Buffer"));

    m_perObjectCb = m_device->createBuffer(nvrhi::BufferDesc{}
        .setByteSize(sizeof(PerObjectData))
        .setIsConstantBuffer(true)
        .setIsVolatile(true)
        .setMaxVersions(16)
        .setDebugName("PerObject Constant Buffer"));

    // Create binding set
    const nvrhi::BindingSetDesc bsDesc{ nvrhi::BindingSetDesc{}
        .addItem(nvrhi::BindingSetItem::ConstantBuffer(0, m_perFrameCb))
        .addItem(nvrhi::BindingSetItem::ConstantBuffer(1, m_perObjectCb))
    };

    m_bs = m_device->createBindingSet(bsDesc, m_bl);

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
    m_vbBinding = nvrhi::VertexBufferBinding{}.setBuffer(m_vb);

    // Create index buffer
    constexpr std::array<uint16_t, 6> indexData{
        0, 3, 2,
        0, 2, 1
    };

    m_drawArguments = {
        nvrhi::DrawArguments{}.setVertexCount(static_cast<uint32_t>(indexData.size()))
    };

    const nvrhi::BufferDesc ibDesc{ nvrhi::BufferDesc{}
        .setByteSize(sizeof(uint16_t) * indexData.size())
        .setIsIndexBuffer(true)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::IndexBuffer)
        .setDebugName("Index Buffer")
    };

    m_ib = m_device->createBuffer(ibDesc);
    m_ibBinding = nvrhi::IndexBufferBinding{}
        .setBuffer(m_ib)
        .setFormat(nvrhi::Format::R16_UINT);

    // Craete command list
    m_commandList = m_device->createCommandList();

    // Fill in resources
    m_commandList->open();
    m_commandList->writeBuffer(m_vb, vertexData.data(), sizeof(Vertex) * vertexData.size());
    m_commandList->writeBuffer(m_ib, indexData.data(), sizeof(uint16_t) * indexData.size());
    m_commandList->close();

    m_device->executeCommandList(m_commandList);
}

void Renderer2D::createRenderTargets(uint32_t width, uint32_t height, nvrhi::Format colorFormat)
{
    m_sceneColor = nullptr;
    m_sceneDepth = nullptr;
    m_sceneFramebuffer = nullptr;

    nvrhi::TextureDesc colorDesc{};
    colorDesc.width = width;
    colorDesc.height = height;
    colorDesc.format = colorFormat;
    colorDesc.isRenderTarget = true;
    colorDesc.clearValue = m_clearColor;
    colorDesc.enableAutomaticStateTracking(nvrhi::ResourceStates::RenderTarget);
    colorDesc.debugName = "SceneColor";

    m_sceneColor = m_device->createTexture(colorDesc);

    nvrhi::TextureDesc depthDesc{};
    depthDesc.width = width;
    depthDesc.height = height;
    depthDesc.format = nvrhi::Format::D32;
    depthDesc.isRenderTarget = true;
    depthDesc.isTypeless = true;
    depthDesc.clearValue = nvrhi::Color{ 0.0f };
    depthDesc.enableAutomaticStateTracking(nvrhi::ResourceStates::DepthWrite);
    depthDesc.debugName = "SceneDepth";

    m_sceneDepth = m_device->createTexture(depthDesc);

    m_sceneFramebuffer = m_device->createFramebuffer(nvrhi::FramebufferDesc{}
        .addColorAttachment(m_sceneColor)
        .setDepthAttachment(m_sceneDepth));

    m_viewportState = nvrhi::ViewportState{}.addViewportAndScissorRect(nvrhi::Viewport{ static_cast<float>(width), static_cast<float>(height) });
}


void Renderer2D::beginScene(const Camera& camera)
{
    m_commandList->open();

    nvrhi::utils::ClearColorAttachment(m_commandList, m_sceneFramebuffer, 0, m_clearColor);
    nvrhi::utils::ClearDepthStencilAttachment(m_commandList, m_sceneFramebuffer, 0.0f, 0);

    PerFrameData perFrameData{ .viewProj = camera.getViewProjection() };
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

void Renderer2D::drawQuad(math::fvec color, math::fmat transform)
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
