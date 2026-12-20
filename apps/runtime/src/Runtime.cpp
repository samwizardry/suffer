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
    const suffer::platform::WindowDesc& windowDesc,
    suffer::platform::IWindow& window,
    suffer::core::EventBus& eventBus)
{
    suffer::rhi::RenderDeviceDesc renderDeviceDesc;
    renderDeviceDesc.enableDebugRuntime = true;
    renderDeviceDesc.enableGPUValidation = true;
    renderDeviceDesc.treatWarningsAsErrors = false;

    renderDeviceDesc.logBufferLifetime = true;
    renderDeviceDesc.enableNvrhiValidationLayer = true;

    renderDeviceDesc.backBufferWidth = windowDesc.width;
    renderDeviceDesc.backBufferHeight = windowDesc.height;

    renderDeviceDesc.vsyncEnabled = true;

#ifdef SUFFER_WITH_D3D12
    return suffer::rhi::d3d12::createRenderDevice(renderDeviceDesc, window, eventBus);
#else
    return nullptr;
#endif
}

suffer::core::Scope<suffer::rhi::IShaderCompiler> createShaderCompiler()
{
#ifdef SUFFER_WITH_D3D12
    return suffer::rhi::d3d12::createShaderCompiler();
#else
    return nullptr;
#endif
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
    windowDesc.title = "Runtime";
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
    suffer::core::Scope<suffer::rhi::RenderDevice> renderDevice = createRenderDevice(windowDesc, *window, *eventBus);
    if (!renderDevice)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Render device creation failed!");
        return 1;
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "{} render device created.", renderDevice->getRendererName());

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating shader compiler.");
    suffer::core::Scope<suffer::rhi::IShaderCompiler> shaderCompiler = createShaderCompiler();
    if (!shaderCompiler)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Shader compiler creation failed!");
        return 1;
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "Shader compiler created.");

    suffer::core::Scope<suffer::client::ClientHost> host =
        suffer::core::createScope<suffer::client::ClientHost>(*eventBus, *platform, *window, *renderDevice, *shaderCompiler);

    const int result = host->run();

    if (result != 0)
    {
        SUFFER_LOG_ERROR(RuntimeLogCategory, "Something went wrong while running!");
    }

    SUFFER_LOG_INFO(RuntimeLogCategory, "Shutting down runtime...");

    host.reset();
    shaderCompiler.reset();
    renderDevice.reset();
    window.reset();
    platform.reset();
    eventBus.reset();

    suffer::core::Log::shutdown();

    return result;
}
