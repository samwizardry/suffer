// std
#include <filesystem>
#include <string_view>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Log.h>
#include <suffer/core/os/OS.h>
#include <suffer/core/events/EventBus.h>

#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>

#include <suffer/rhi/RHI.h>
#ifdef SUFFER_WITH_D3D12
#include <suffer/rhi/d3d12/D3D12.h>
#endif

#include <suffer/client/ClientHost.h>
#include <suffer/client/IApplication.h>

#ifdef SUFFER_GAME_BOMBERMAN
#include <games/bm/client/Game.h>
#else
#error "No SUFFER_GAME_* macro defined!"
#endif

// target
#include "Constants.h"

#ifdef SUFFER_WITH_D3D12
SUFFER_D3D12_AGILITY_EXPORTS;
#endif

namespace {

struct LogGuard
{
public:
    explicit LogGuard(const suffer::core::LogConfig& config = {})
    {
        suffer::core::Log::init(config);
    }

    ~LogGuard()
    {
        suffer::core::Log::shutdown();
    }

    LogGuard(const LogGuard&) = delete;
    LogGuard& operator=(const LogGuard&) = delete;
    LogGuard(LogGuard&&) = delete;
    LogGuard& operator=(LogGuard&&) = delete;
};

struct LaunchArgs
{
    std::filesystem::path shaderDirectory;
    bool enableGpuValidation{ SUFFER_ENABLE_GPU_VALIDATION != 0 };
    bool vsyncEnabled{ true };
};

LaunchArgs parseArgs(int argc, char** argv)
{
    LaunchArgs args{};

    for (int i = 1; i < argc; ++i)
    {
        const std::string_view arg{ argv[i] };

        if (arg.starts_with("--shaders="))
        {
            args.shaderDirectory = arg.substr(std::string_view{ "--shaders=" }.size());
        }
        else if (arg == "--gpu-validation")
        {
            args.enableGpuValidation = true;
        }
        else if (arg == "--no-vsync")
        {
            args.vsyncEnabled = false;
        }
        else
        {
            SUFFER_LOG_WARN(RuntimeLogCategory, "Unknown CLI argument: '{}'", arg);
        }
    }

    if (args.shaderDirectory.empty())
    {
        args.shaderDirectory = suffer::core::os::getExecutableDirectory() / "shaders";
    }

    return args;
}

int failStartup(std::string_view message)
{
    SUFFER_LOG_FATAL(RuntimeLogCategory, "{}", message);
    suffer::platform::showFatalErrorDialog("Suffer - Fatal Error", message);
    return 1;
}

suffer::core::Scope<suffer::rhi::IRenderDevice> createRenderDevice(
    suffer::platform::IWindow& window,
    suffer::core::EventBus& eventBus,
    const LaunchArgs& args)
{
    suffer::rhi::RenderDeviceDesc renderDeviceDesc;
    renderDeviceDesc.enableDebugRuntime = args.enableGpuValidation;
    renderDeviceDesc.enableGPUValidation = args.enableGpuValidation;
    renderDeviceDesc.enableDred = SUFFER_ENABLE_DEV_TOOLS;
    renderDeviceDesc.treatWarningsAsErrors = false;

    renderDeviceDesc.logBufferLifetime = args.enableGpuValidation;
    renderDeviceDesc.enableNvrhiValidationLayer = args.enableGpuValidation;

    auto size = window.getPixelSize();
    renderDeviceDesc.backBufferWidth = size.width;
    renderDeviceDesc.backBufferHeight = size.height;

    renderDeviceDesc.vsyncEnabled = args.vsyncEnabled;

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
    return suffer::core::createScope<games::bm::client::Game>();
#else
    return nullptr;
#endif
}

}

int main(int argc, char** argv)
{
    const LogGuard logGuard{ { .appName = "runtime" } };
    const LaunchArgs args = parseArgs(argc, argv);

    SUFFER_LOG_INFO(RuntimeLogCategory, "Initializing runtime...");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating event bus.");
    suffer::core::Scope<suffer::core::EventBus> eventBus = suffer::core::createScope<suffer::core::EventBus>();
    SUFFER_LOG_INFO(RuntimeLogCategory, "Event bus created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating platform.");
    suffer::core::Scope<suffer::platform::IPlatform> platform = suffer::platform::createPlatform(*eventBus);
    if (!platform)
    {
        return failStartup("Failed to create platform!");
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
        return failStartup("Failed to create window!");
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "Window created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating render device.");
    suffer::core::Scope<suffer::rhi::IRenderDevice> renderDevice = createRenderDevice(*window, *eventBus, args);
    if (!renderDevice)
    {
        return failStartup("Failed to create render device!");
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "{} render device created.", renderDevice->getRendererName());

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating shader compiler.");
    suffer::core::Scope<suffer::rhi::IShaderCompiler> shaderCompiler = createShaderCompiler();
    if (!shaderCompiler)
    {
        return failStartup("Failed to create shader compiler!");
    }
    SUFFER_LOG_INFO(RuntimeLogCategory, "Shader compiler created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating application.");
    suffer::core::Scope<suffer::client::IApplication> app{ createApplication() };
    if (!app)
    {
        return failStartup("Failed to create an application!");
    }

    suffer::client::ClientHostDesc hostDesc{};
    hostDesc.shaderDirectory = args.shaderDirectory;
    hostDesc.enableShaderDebug = SUFFER_ENABLE_SHADER_DEBUG;

    suffer::core::Scope<suffer::client::ClientHost> host = suffer::core::createScope<suffer::client::ClientHost>(
        hostDesc, *eventBus, *platform, *window, *renderDevice, *shaderCompiler, *app);

    const int result = host->run();

    if (result != 0)
    {
        suffer::platform::showFatalErrorDialog("Suffer - Fatal Error", "Something went wrong while running!");
    }

    SUFFER_LOG_INFO(RuntimeLogCategory, "Shutting down runtime...");

    host.reset();
    app.reset();
    shaderCompiler.reset();
    renderDevice.reset();
    window.reset();
    platform.reset();
    eventBus.reset();

    return result;
}
