// std
#include <chrono>
#include <vector>
#include <cstdint>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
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

inline constexpr core::LogCategory EZLogCategory{ .name = "EZ" };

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
    nvrhi::CommandListHandle commandList = device->createCommandList();

    // VERTEX BUFFER
    //std::array<float, 28> vertices
    //{
    //     0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,  // top right
    //     0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,  // bottom right
    //    -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f,  // bottom left
    //    -0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,  // top left
    //};

    // INDEX BUFFER
    //std::array<uint32_t, 6> indices =
    //{
    //    0, 1, 3,
    //    1, 2, 3
    //};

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

        if (rd->beginFrame())
        {
            commandList->open();

            nvrhi::utils::ClearColorAttachment(
                commandList,
                rd->getCurrentFramebuffer(),
                0,
                nvrhi::Color{ .15f, .15f, .15f, 1.f });

            // nvrhi::GraphicsState state;
            // state.pipeline = pipeline;
            // state.framebuffer = framebuffer;
            // state.viewport.addViewportAndScissorRect(nvrhi::Viewport(1280.f, 720.f));
            // state.addVertexBuffer({ vertexBuffer, 0, 0 });
            // commandList->setGraphicsState(state);
            // commandList->draw(nvrhi::DrawArguments{}.setVertexCount(3));

            commandList->close();
            device->executeCommandList(commandList);
            (void)rd->endFrame();
        }
    }

    device->waitForIdle();
    commandList = nullptr;

    rd.reset();
    window.reset();
    pl.reset();
    bus.reset();
    core::Log::shutdown();

    return 0;
}
