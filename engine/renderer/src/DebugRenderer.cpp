// decl
#include <suffer/renderer/DebugRenderer.h>

// std
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

// deps
#include <nvrhi/nvrhi.h>
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/core/math/Math.h>
#include <suffer/renderer/RenderView.h>
#include <suffer/renderer/ShaderFactory.h>

// target
#include "Constants.h"

namespace suffer::renderer {

DebugRenderer::DebugRenderer(nvrhi::IDevice& device)
    : m_device{ &device }
{
}

DebugRenderer::~DebugRenderer()
{
    m_vertexBuffer = nullptr;
    m_psoOverlay = nullptr;
    m_psoDepth = nullptr;
    m_bs = nullptr;
    m_perFrameCb = nullptr;
    m_bl = nullptr;
    m_il = nullptr;
    m_ps = nullptr;
    m_vs = nullptr;
}

core::Scope<DebugRenderer> DebugRenderer::create(nvrhi::IDevice& device, ShaderFactory& shaderFactory)
{
    core::Scope<DebugRenderer> renderer{ new DebugRenderer{ device } };
    if (!renderer->init(shaderFactory))
    {
        return nullptr;
    }
    return renderer;
}

bool DebugRenderer::init(ShaderFactory& shaderFactory)
{
    m_vs = shaderFactory.getOrLoad("debug_line_vs.hlsl", "main", nvrhi::ShaderType::Vertex);
    if (!m_vs)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Could not load 'debug_line_vs.hlsl'.");
        return false;
    }

    m_ps = shaderFactory.getOrLoad("debug_line_ps.hlsl", "main", nvrhi::ShaderType::Pixel);
    if (!m_ps)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Could not load 'debug_line_ps.hlsl'.");
        return false;
    }

    const std::array<nvrhi::VertexAttributeDesc, 2> attributes{
        nvrhi::VertexAttributeDesc{}
            .setName("POSITION")
            .setFormat(nvrhi::Format::RGB32_FLOAT)
            .setOffset(offsetof(DebugVertex, position))
            .setElementStride(sizeof(DebugVertex)),
        nvrhi::VertexAttributeDesc{}
            .setName("COLOR")
            .setFormat(nvrhi::Format::RGBA8_UNORM)
            .setOffset(offsetof(DebugVertex, colorRgba8))
            .setElementStride(sizeof(DebugVertex))
    };

    m_il = m_device->createInputLayout(attributes.data(), static_cast<std::uint32_t>(attributes.size()), m_vs);
    if (!m_il)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Failed to create input layout.");
        return false;
    }

    const nvrhi::BindingLayoutDesc blDesc = nvrhi::BindingLayoutDesc{}
        .setVisibility(nvrhi::ShaderType::Vertex)
        .addItem(nvrhi::BindingLayoutItem::VolatileConstantBuffer(0));

    m_bl = m_device->createBindingLayout(blDesc);
    if (!m_bl)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Failed to create binding layout.");
        return false;
    }

    m_perFrameCb = m_device->createBuffer(nvrhi::BufferDesc{}
        .setByteSize(sizeof(PerFrameData))
        .setIsConstantBuffer(true)
        .setIsVolatile(true)
        .setMaxVersions(16)
        .setDebugName("DebugRenderer PerFrame CB"));

    if (!m_perFrameCb)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Failed to create PerFrame constant buffer.");
        return false;
    }

    m_bs = m_device->createBindingSet(
        nvrhi::BindingSetDesc{}.addItem(nvrhi::BindingSetItem::ConstantBuffer(0, m_perFrameCb)),
        m_bl);

    if (!m_bs)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Failed to create binding set.");
        return false;
    }

    return ensureVertexBuffer(4096);
}

bool DebugRenderer::ensurePipelines(const nvrhi::FramebufferInfo& fbInfo)
{
    if (m_hasCachedFbInfo && m_cachedFbInfo == fbInfo && m_psoDepth && m_psoOverlay)
    {
        return true;
    }

    nvrhi::GraphicsPipelineDesc psoDesc{};
    psoDesc
        .setPrimType(nvrhi::PrimitiveType::LineList)
        .setVertexShader(m_vs)
        .setPixelShader(m_ps)
        .setInputLayout(m_il)
        .addBindingLayout(m_bl);

    psoDesc.renderState.rasterState.setCullNone();

    // Reversed-Z: Near=1.0, Far=0.0 -> GreaterOrEqual
    psoDesc.renderState.depthStencilState
        .enableDepthTest()
        .disableDepthWrite()
        .setDepthFunc(nvrhi::ComparisonFunc::GreaterOrEqual);

    m_psoDepth = m_device->createGraphicsPipeline(psoDesc, fbInfo);
    if (!m_psoDepth)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Failed to create depth-tested line PSO.");
        return false;
    }

    psoDesc.renderState.depthStencilState
        .disableDepthTest()
        .disableDepthWrite();

    m_psoOverlay = m_device->createGraphicsPipeline(psoDesc, fbInfo);
    if (!m_psoOverlay)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Failed to create overlay line PSO.");
        return false;
    }

    m_cachedFbInfo = fbInfo;
    m_hasCachedFbInfo = true;
    return true;
}

bool DebugRenderer::ensureVertexBuffer(std::size_t requiredVertices)
{
    if (requiredVertices <= m_vertexCapacity && m_vertexBuffer)
    {
        return true;
    }

    const std::size_t newCapacity = std::max(requiredVertices, std::max<std::size_t>(m_vertexCapacity * 2u, 4096u));
    const nvrhi::BufferDesc vbDesc = nvrhi::BufferDesc{}
        .setByteSize(newCapacity * sizeof(DebugVertex))
        .setIsVertexBuffer(true)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::VertexBuffer)
        .setDebugName("DebugRenderer Line VB");

    nvrhi::BufferHandle newBuffer = m_device->createBuffer(vbDesc);
    if (!newBuffer)
    {
        SUFFER_LOG_ERROR(DebugRendererLogCategory, "Failed to create vertex buffer (capacity={}).", newCapacity);
        return false;
    }

    m_vertexBuffer = std::move(newBuffer);
    m_vertexCapacity = newCapacity;
    return true;
}

void DebugRenderer::drawLine(const math::float3& a, const math::float3& b, std::uint32_t rgba8, bool depthTested)
{
    auto& target = depthTested ? m_depthVertices : m_overlayVertices;
    target.push_back(DebugVertex{ .position = a, .colorRgba8 = rgba8 });
    target.push_back(DebugVertex{ .position = b, .colorRgba8 = rgba8 });
}

void SUFFER_MATH_CALLCONV DebugRenderer::drawLine(math::fvec a, math::fvec b, std::uint32_t rgba8, bool depthTested)
{
    auto& target = depthTested ? m_depthVertices : m_overlayVertices;

    DebugVertex v1{ .colorRgba8 = rgba8 };
    DebugVertex v2{ .colorRgba8 = rgba8 };

    math::storeFloat3(&v1.position, a);
    math::storeFloat3(&v2.position, b);

    target.push_back(v1);
    target.push_back(v2);
}

void DebugRenderer::drawBox(const math::float3& minBounds, const math::float3& maxBounds, std::uint32_t rgba8, bool depthTested)
{
    const math::float3 c000{ minBounds.x, minBounds.y, minBounds.z };
    const math::float3 c100{ maxBounds.x, minBounds.y, minBounds.z };
    const math::float3 c110{ maxBounds.x, maxBounds.y, minBounds.z };
    const math::float3 c010{ minBounds.x, maxBounds.y, minBounds.z };

    const math::float3 c001{ minBounds.x, minBounds.y, maxBounds.z };
    const math::float3 c101{ maxBounds.x, minBounds.y, maxBounds.z };
    const math::float3 c111{ maxBounds.x, maxBounds.y, maxBounds.z };
    const math::float3 c011{ minBounds.x, maxBounds.y, maxBounds.z };

    // Bottom
    drawLine(c000, c100, rgba8, depthTested);
    drawLine(c100, c101, rgba8, depthTested);
    drawLine(c101, c001, rgba8, depthTested);
    drawLine(c001, c000, rgba8, depthTested);
    // Top
    drawLine(c010, c110, rgba8, depthTested);
    drawLine(c110, c111, rgba8, depthTested);
    drawLine(c111, c011, rgba8, depthTested);
    drawLine(c011, c010, rgba8, depthTested);
    // Vertical edges
    drawLine(c000, c010, rgba8, depthTested);
    drawLine(c100, c110, rgba8, depthTested);
    drawLine(c101, c111, rgba8, depthTested);
    drawLine(c001, c011, rgba8, depthTested);
}

void SUFFER_MATH_CALLCONV DebugRenderer::drawAxes(math::fmat transform, float length, bool depthTested)
{
    auto origin = transform.r[3];
    math::vec xEnd = math::vecAdd(origin, math::vecScale(transform.r[0], length));
    math::vec yEnd = math::vecAdd(origin, math::vecScale(transform.r[1], length));
    math::vec zEnd = math::vecAdd(origin, math::vecScale(transform.r[2], length));

    drawLine(origin, xEnd, DebugColors::Red, depthTested);
    drawLine(origin, yEnd, DebugColors::Green, depthTested);
    drawLine(origin, zEnd, DebugColors::Blue, depthTested);
}

void DebugRenderer::drawGrid(float halfExtent, float step, std::uint32_t rgba8, float y, bool depthTested)
{
    if (halfExtent <= 0.0f || step <= 0.0f)
    {
        return;
    }

    const int count = static_cast<int>(halfExtent / step);
    const float extent = static_cast<float>(count) * step;

    for (int i = -count; i <= count; ++i)
    {
        const float coord = static_cast<float>(i) * step;
        drawLine(math::float3{ coord, y, -extent }, math::float3{ coord, y, extent }, rgba8, depthTested);
        drawLine(math::float3{ -extent, y, coord }, math::float3{ extent, y, coord }, rgba8, depthTested);
    }
}

void DebugRenderer::render(
    nvrhi::ICommandList& commandList,
    nvrhi::IFramebuffer& framebuffer,
    const nvrhi::ViewportState& viewport,
    const RenderView& view)
{
    const std::size_t depthCount = m_depthVertices.size();
    const std::size_t overlayCount = m_overlayVertices.size();
    const std::size_t totalVertices = depthCount + overlayCount;

    if (totalVertices == 0)
    {
        return;
    }

    if (!ensurePipelines(framebuffer.getFramebufferInfo()) || !ensureVertexBuffer(totalVertices))
    {
        return;
    }

    m_uploadScratch.clear();
    m_uploadScratch.reserve(totalVertices);
    m_uploadScratch.insert(m_uploadScratch.end(), m_depthVertices.begin(), m_depthVertices.end());
    m_uploadScratch.insert(m_uploadScratch.end(), m_overlayVertices.begin(), m_overlayVertices.end());

    const PerFrameData perFrame{ .viewProj = view.viewProj };
    commandList.writeBuffer(m_perFrameCb, &perFrame, sizeof(PerFrameData));

    commandList.writeBuffer(m_vertexBuffer, m_uploadScratch.data(), totalVertices * sizeof(DebugVertex));
    commandList.setBufferState(m_vertexBuffer, nvrhi::ResourceStates::VertexBuffer);

    const auto vbBinding = nvrhi::VertexBufferBinding{}.setBuffer(m_vertexBuffer);

    auto drawBatch = [&](nvrhi::IGraphicsPipeline* pso, std::uint32_t startVertex, std::uint32_t vertexCount)
        {
            auto state = nvrhi::GraphicsState{}
                .setPipeline(pso)
                .setFramebuffer(&framebuffer)
                .setViewport(viewport)
                .addBindingSet(m_bs)
                .addVertexBuffer(vbBinding);

            commandList.setGraphicsState(state);
            commandList.draw(nvrhi::DrawArguments{}
                .setStartVertexLocation(startVertex)
                .setVertexCount(vertexCount));
        };

    if (depthCount > 0)
    {
        drawBatch(m_psoDepth, 0u, static_cast<std::uint32_t>(depthCount));
    }

    if (overlayCount > 0)
    {
        drawBatch(m_psoOverlay, static_cast<std::uint32_t>(depthCount), static_cast<std::uint32_t>(overlayCount));
    }
}

void DebugRenderer::clear() noexcept
{
    m_depthVertices.clear();
    m_overlayVertices.clear();
}

}
