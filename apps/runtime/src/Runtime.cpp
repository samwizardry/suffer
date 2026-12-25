#include <suffer/core/CoreMacros.h>
#include <suffer/core/LogMacros.h>
#include <suffer/rhi/d3d12/D3D12Macros.h>
#include <entt/entt.hpp>

import std;

import suffer.core;
import suffer.core.log;
import suffer.core.eventbus;

import suffer.platform;
import suffer.platform.window;

import suffer.rhi;
#ifdef SUFFER_WITH_D3D12
import suffer.rhi.d3d12;
#endif

import suffer.client.application;
import suffer.client.clienthost;

#ifdef SUFFER_GAME_BOMBERMAN
import games.bomberman.game;
#else
#error "No SUFFER_GAME_* macro defined!"
#endif

import suffer.runtime.constants;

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
    renderDeviceDesc.enableDebugRuntime = SUFFER_ENABLE_GPU_VALIDATION;
    renderDeviceDesc.enableGPUValidation = SUFFER_ENABLE_GPU_VALIDATION;
    renderDeviceDesc.treatWarningsAsErrors = false;

    renderDeviceDesc.logBufferLifetime = SUFFER_ENABLE_GPU_VALIDATION;
    renderDeviceDesc.enableNvrhiValidationLayer = SUFFER_ENABLE_GPU_VALIDATION;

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

suffer::core::Scope<suffer::client::IApplication> createApplication()
{
#ifdef SUFFER_GAME_BOMBERMAN
    return suffer::core::createScope<games::bomberman::Game>();
#else
    return nullptr;
#endif
}

}

int main() // NOLINT(bugprone-exception-escape)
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
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Failed to create platform!");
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
#endif

    suffer::core::Scope<suffer::platform::IWindow> window = platform->createWindow(windowDesc);
    if (!window)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Failed to create window!");
        return 1;
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "Window created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating render device.");
    suffer::core::Scope<suffer::rhi::RenderDevice> renderDevice = createRenderDevice(windowDesc, *window, *eventBus);
    if (!renderDevice)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Failed to create render device!");
        return 1;
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "{} render device created.", renderDevice->getRendererName());

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating shader compiler.");
    suffer::core::Scope<suffer::rhi::IShaderCompiler> shaderCompiler = createShaderCompiler();
    if (!shaderCompiler)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Failed to create shader compiler!");
        return 1;
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "Shader compiler created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating application.");
    suffer::core::Scope<suffer::client::IApplication> app{ createApplication() };
    if (!app)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Failed to create an application!");
        return 1;
    }

    suffer::client::ClientHostDesc hostDesc{};
    hostDesc.shaderDirectory = "K:/source/suffer/shaders";
    hostDesc.enableShaderDebug = SUFFER_ENABLE_SHADER_DEBUG;

    suffer::core::Scope<suffer::client::ClientHost> host = suffer::core::createScope<suffer::client::ClientHost>(
        hostDesc, *eventBus, *platform, *window, *renderDevice, *shaderCompiler, *app);

    const int result = host->run();

    if (result != 0)
    {
        SUFFER_LOG_FATAL(RuntimeLogCategory, "Something went wrong while running!");
    }

    SUFFER_LOG_INFO(RuntimeLogCategory, "Shutting down runtime...");

    host.reset();
    app.reset();
    shaderCompiler.reset();
    renderDevice.reset();
    window.reset();
    platform.reset();
    eventBus.reset();

    suffer::core::Log::shutdown();

    return result;
}
