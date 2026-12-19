// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/core/EventBus.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

#ifdef SUFFER_WITH_D3D12
#include <suffer/rhi/d3d12/D3D12.h>
#endif // SUFFER_WITH_D3D12

#include <suffer/client/ClientHost.h>

// target
#include "Constants.h"

#ifdef SUFFER_WITH_D3D12
SUFFER_D3D12_AGILITY_EXPORTS;
#endif

namespace {

suffer::core::Scope<suffer::rhi::RenderDevice> createRenderDevice(
    suffer::platform::IWindow& window,
    suffer::core::EventBus& eventBus)
{
    suffer::rhi::RenderDeviceDesc renderDeviceDesc;
    renderDeviceDesc.enableDebugRuntime = true;
    renderDeviceDesc.enableGPUValidation = true;
    renderDeviceDesc.logBufferLifetime = true;
    renderDeviceDesc.enableNvrhiValidationLayer = true;
    renderDeviceDesc.vsyncEnabled = true;

#ifdef SUFFER_WITH_D3D12
    return suffer::rhi::d3d12::createRenderDevice(renderDeviceDesc, window, eventBus);
#endif // SUFFER_WITH_D3D12

    return nullptr;
}

}

int main()
{
    suffer::core::Log::init();

    SUFFER_LOG_INFO(RuntimeLogCategory, "Initializing runtime...");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating event bus.");
    suffer::core::Scope<suffer::core::EventBus> eventBus = suffer::core::createScope<suffer::core::EventBus>();
    SUFFER_LOG_INFO(RuntimeLogCategory, "Event bus created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating platform.");
    suffer::core::Scope<suffer::platform::IPlatform> platform = suffer::platform::createPlatform(*eventBus);
    if (!platform)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Platform creation failed!");
        return 1;
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "Platform created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating window.");
    suffer::platform::WindowDesc windowDesc;
    windowDesc.title = "EZ";
    windowDesc.width = 1280;
    windowDesc.height = 720;
    windowDesc.windowHints = suffer::platform::WindowHints::Resizable;
#ifdef SUFFER_WITH_D3D12
    windowDesc.graphicsAPIHint = suffer::platform::GraphicsAPIHint::D3D12;
#endif // SUFFER_WITH_D3D12

    suffer::core::Scope<suffer::platform::IWindow> window = platform->createWindow(windowDesc);
    if (!window)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Window creation failed!");
        return 1;
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "Window created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating render device.");
    suffer::core::Scope<suffer::rhi::RenderDevice> renderDevice = createRenderDevice(*window, *eventBus);
    if (!renderDevice)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Render device creation failed!");
        return 1;
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "{} render device created.", renderDevice->getRendererName());

    suffer::core::Scope<suffer::client::ClientHost> host =
        suffer::core::createScope<suffer::client::ClientHost>(*platform, *window, *renderDevice);

    host->run();

    SUFFER_LOG_INFO(RuntimeLogCategory, "Shutting down runtime...");

    host.reset();
    renderDevice.reset();
    window.reset();
    platform.reset();
    eventBus.reset();

    suffer::core::Log::shutdown();

    return 0;
}
