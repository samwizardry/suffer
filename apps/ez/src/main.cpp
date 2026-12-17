// std
#include <chrono>
#include <vector>
#include <array>
#include <cstdint>
#include <cstddef>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/core/Math.h>
#include <suffer/core/EventBus.h>
#include <suffer/platform/IWindow.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/Input.h>
#include <suffer/rhi/RHI.h>
#include <suffer/rhi/d3d12/D3D12.h>
#include <nvrhi/utils.h>

#ifdef SUFFER_WITH_D3D12
SUFFER_D3D12_AGILITY_EXPORTS;
#endif

using namespace suffer;
using Scancode = platform::Scancode;
using MouseButtons = platform::MouseButtons;

namespace {
inline constexpr core::LogCategory EZLogCategory{ .name = "EZ" };

struct Vertex
{
    math::float3 position;
    math::float4 color;
};

struct PerFrameConstants
{
    math::float4x4 viewProj;
};

struct PerObjectConstants
{
    math::float4x4 model;
};

}

int main()
{
#pragma region init

    core::Log::init();
    SUFFER_LOG_INFO(EZLogCategory, "Starting ez app.");

    SUFFER_LOG_INFO(EZLogCategory, "Creating event bus.");
    core::Scope<core::EventBus> bus = core::createScope<core::EventBus>();

    SUFFER_LOG_INFO(EZLogCategory, "Creating platform.");
    auto pl = platform::createPlatform(*bus);
    if (!pl)
    {
        SUFFER_LOG_FATAL(EZLogCategory, "Failed to initialize platform.");
        return 1;
    }

    SUFFER_LOG_INFO(EZLogCategory, "Creating window.");
    platform::WindowDesc windowDesc{};
    windowDesc.title = "EZ";
    windowDesc.width = 1280;
    windowDesc.height = 720;
    windowDesc.windowHints = platform::WindowHints::Resizable;
    windowDesc.graphicsAPIHint = platform::GraphicsAPIHint::D3D12;

    auto window = pl->createWindow(windowDesc);
    if (!window)
    {
        SUFFER_LOG_FATAL(EZLogCategory, "Failed to initialize window.");
        return 1;
    }

    SUFFER_LOG_INFO(EZLogCategory, "Creating render device.");
    rhi::RenderDeviceDesc desc{};
    desc.vsyncEnabled = true;
    desc.enableDebugRuntime = true;
    desc.enableGPUValidation = true;
    desc.logBufferLifetime = true;
    desc.enableNvrhiValidationLayer = true;
    auto rd = rhi::d3d12::createRenderDevice(desc, *bus, *window);
    if (!rd)
    {
        SUFFER_LOG_FATAL(EZLogCategory, "Failed to initialize RenderDevice.");
        return 1;
    }
    SUFFER_LOG_INFO(EZLogCategory, "Created {} RenderDevice.", rd->getRendererName());

#pragma endregion

    nvrhi::IDevice* device = rd->getDevice();

#pragma region Create shader

    rhi::CompiledShader compiledVS;
    if (!rhi::d3d12::compileShader(L"K:/source/suffer/shaders/color_vs.hlsl", L"main", L"vs_6_2", true, compiledVS))
    {
        return 1;
    }

    rhi::CompiledShader compiledPS;
    if (!rhi::d3d12::compileShader(L"K:/source/suffer/shaders/color_ps.hlsl", L"main", L"ps_6_2", true, compiledPS))
    {
        return 1;
    }

    auto vs = device->createShader(
        nvrhi::ShaderDesc{}
            .setShaderType(nvrhi::ShaderType::Vertex)
            .setDebugName("color_vs.hlsl"),
        compiledVS.bytecode.data(), compiledVS.bytecode.size());

    auto ps = device->createShader(
        nvrhi::ShaderDesc{}
        .setShaderType(nvrhi::ShaderType::Pixel)
        .setDebugName("color_ps.hlsl"),
        compiledPS.bytecode.data(), compiledPS.bytecode.size());

#pragma endregion

#pragma region Create input layout

    std::vector<nvrhi::VertexAttributeDesc> inputLyoutDesc{};

    inputLyoutDesc.push_back(nvrhi::VertexAttributeDesc{}
        .setName("POSITION")
        .setFormat(nvrhi::Format::RGB32_FLOAT)
        .setOffset(offsetof(Vertex, position))
        .setElementStride(sizeof(Vertex))
    );

    inputLyoutDesc.push_back(nvrhi::VertexAttributeDesc{}
        .setName("COLOR")
        .setFormat(nvrhi::Format::RGBA32_FLOAT)
        .setOffset(offsetof(Vertex, color))
        .setElementStride(sizeof(Vertex))
    );

    auto il = device->createInputLayout(inputLyoutDesc.data(), inputLyoutDesc.size(), nullptr);

#pragma endregion

#pragma region Create binding layout

    auto blDesc = nvrhi::BindingLayoutDesc()
        .setVisibility(nvrhi::ShaderType::All)
        .addItem(nvrhi::BindingLayoutItem::VolatileConstantBuffer(0))   // per frame constants at b0
        .addItem(nvrhi::BindingLayoutItem::VolatileConstantBuffer(1)); // per object constants at b1

    auto bl = device->createBindingLayout(blDesc);

#pragma endregion

#pragma region Create PSO

    auto pipelineDesc = nvrhi::GraphicsPipelineDesc{}
        .setVertexShader(vs)
        .setPixelShader(ps)
        .setInputLayout(il)
        .addBindingLayout(bl);

    pipelineDesc.renderState.depthStencilState.disableDepthTest();
    pipelineDesc.renderState.depthStencilState.disableDepthWrite();
    pipelineDesc.renderState.depthStencilState.disableStencil();

    auto pso = device->createGraphicsPipeline(pipelineDesc, rd->getFramebuffer(0)->getFramebufferInfo());

#pragma endregion

    nvrhi::CommandListHandle commandList = device->createCommandList();

#pragma region Create constant buffers

    auto perFrameCb = device->createBuffer(nvrhi::BufferDesc{}
        .setByteSize(sizeof(PerFrameConstants))
        .setIsConstantBuffer(true)
        .setIsVolatile(true)
        .setMaxVersions(16)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::ConstantBuffer)
        .setDebugName("PerFrame Constant Buffer"));

    auto perObjectCb = device->createBuffer(nvrhi::BufferDesc{}
        .setByteSize(sizeof(PerObjectConstants))
        .setIsConstantBuffer(true)
        .setIsVolatile(true)
        .setMaxVersions(16)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::ConstantBuffer)
        .setDebugName("PerObject Constant Buffer"));

#pragma endregion

#pragma region Create binding set

    auto bsDesc = nvrhi::BindingSetDesc{}
        .addItem(nvrhi::BindingSetItem::ConstantBuffer(0, perFrameCb))
        .addItem(nvrhi::BindingSetItem::ConstantBuffer(1, perObjectCb));

    auto bs = device->createBindingSet(bsDesc, bl);

#pragma endregion

#pragma region Creating vertex buffer
    const std::vector<Vertex> vertices{
        Vertex{
            .position = math::float3{ 0.5f,  0.5f, 0.0f, },
            .color = math::float4{ 1.0f, 0.0f, 0.0f, 1.0f } },  // top right
        Vertex{
            .position = math::float3{ 0.5f, -0.5f, 0.0f, },
            .color = math::float4{ 0.0f, 1.0f, 0.0f, 1.0f } },  // bottom right
        Vertex{
            .position = math::float3{ -0.5f, -0.5f, 0.0f, },
            .color = math::float4{ 0.0f, 0.0f, 1.0f, 1.0f } }, // bottom left
        Vertex{
            .position = math::float3{ -0.5f,  0.5f, 0.0f, },
            .color = math::float4{ 1.0f, 0.0f, 0.0f, 1.0f } }  // top left
    };

    const auto vbDesc = nvrhi::BufferDesc{}
        .setByteSize(sizeof(Vertex) * vertices.size())
        .setIsVertexBuffer(true)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::VertexBuffer)
        .setDebugName("Vertex Buffer");

    auto vb = device->createBuffer(vbDesc);
    auto vbBinding = nvrhi::VertexBufferBinding{}.setBuffer(vb);
#pragma endregion

#pragma region Create index buffer
    constexpr std::array<uint16_t, 6> indices =
    {
        0, 1, 3,
        1, 2, 3
    };

    const auto ibDesc{ nvrhi::BufferDesc{}
        .setByteSize(sizeof(uint16_t) * indices.size())
        .setIsIndexBuffer(true)
        .enableAutomaticStateTracking(nvrhi::ResourceStates::IndexBuffer)
        .setDebugName("Index Buffer") };

    auto ib = device->createBuffer(ibDesc);
    auto ibBinding = nvrhi::IndexBufferBinding{}
        .setBuffer(ib)
        .setFormat(nvrhi::Format::R16_UINT);
#pragma endregion

#pragma region Fill in resources
    commandList->open();
    commandList->writeBuffer(vb, vertices.data(), sizeof(Vertex) * vertices.size());
    commandList->writeBuffer(ib, indices.data(), sizeof(uint16_t) * indices.size());
    commandList->close();
    device->executeCommandList(commandList);
#pragma endregion

    int frameCount = 0;
    double elapsed = 0.0;

    auto lastTime = std::chrono::system_clock::now();

    const auto& keyboard = pl->getKeyboard();
    const auto& mouse = pl->getMouse();

    while (!pl->shouldClose())
    {
        ++frameCount;

        auto now = std::chrono::system_clock::now();
        auto delta = std::chrono::duration<double>{ now - lastTime }.count();
        lastTime = now;

        elapsed += delta;
        if (elapsed >= 1.0)
        {
            SUFFER_LOG_INFO(EZLogCategory, "FPS: {}", frameCount);
            elapsed -= 1.0;
            frameCount = 0;
        }

        pl->pollEvents();
        bus->dispatch();

        // Update
        math::mat view = DirectX::XMMatrixLookAtRH(
            DirectX::XMVectorSet(.0f, .0f, 5.0f, 1.0f),
            DirectX::XMVectorSet(.0f, .0f, 0.0f, 1.0f),
            DirectX::XMVectorSet(.0f, 1.0f, .0f, 1.0f));
        math::mat proj = DirectX::XMMatrixPerspectiveFovRH(math::toRadians(60.0f), static_cast<float>(rd->getDesc().backBufferWidth) / static_cast<float>(rd->getDesc().backBufferHeight), 0.1f, 100.0f);

        PerFrameConstants pf{};
        math::store(pf.viewProj, view * proj);

        math::mat model = DirectX::XMMatrixIdentity();

        PerObjectConstants po{};
        math::store(po.model, model);

        if (rd->beginFrame())
        {
            auto* fb = rd->getCurrentFramebuffer();

            commandList->open();

            nvrhi::utils::ClearColorAttachment(commandList, fb, 0, nvrhi::Color{ .15f, .15f, .15f, 1.f });

            commandList->writeBuffer(perFrameCb, &pf, sizeof(PerFrameConstants));
            commandList->writeBuffer(perObjectCb, &po, sizeof(PerObjectConstants));

            auto graphicsState = nvrhi::GraphicsState{}
                .setPipeline(pso)
                .setFramebuffer(fb)
                .setViewport(nvrhi::ViewportState{}.addViewportAndScissorRect(nvrhi::Viewport{ static_cast<float>(rd->getDesc().backBufferWidth), static_cast<float>(rd->getDesc().backBufferHeight) }))
                .addBindingSet(bs)
                .addVertexBuffer(vbBinding)
                .setIndexBuffer(ibBinding);

            commandList->setGraphicsState(graphicsState);
            commandList->drawIndexed(nvrhi::DrawArguments{}.setVertexCount(indices.size()));

            commandList->close();
            device->executeCommandList(commandList);
            (void)rd->endFrame();
        }
    }

    device->waitForIdle();
    commandList = nullptr;

    ib = nullptr;
    vb = nullptr;
    bs = nullptr;
    perFrameCb = nullptr;
    perObjectCb = nullptr;
    pso = nullptr;
    bl = nullptr;
    il = nullptr;
    vs = nullptr;
    ps = nullptr;

    rd.reset();
    window.reset();
    pl.reset();
    bus.reset();
    core::Log::shutdown();

    return 0;
}
