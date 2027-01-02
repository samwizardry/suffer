// std
#include <array>
#include <filesystem>
#include <string_view>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/CommandLineArgs.h>
#include <suffer/core/Log.h>
#include <suffer/core/os/OS.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/threading/JobSystem.h>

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

#ifdef SUFFER_WITH_D3D12
SUFFER_D3D12_AGILITY_EXPORTS;
#endif

namespace {

inline constexpr suffer::core::LogCategory RuntimeLogCategory{ .name = "Runtime" };

struct LaunchArgs
{
    std::filesystem::path shaderDirectory;
    bool enableGpuValidation{ SUFFER_ENABLE_GPU_VALIDATION != 0 };
    bool vsyncEnabled{ true };
};

LaunchArgs parseArgs(int argc, char** argv)
{
    const auto cli = suffer::core::CommandLineArgs::parse(argc, argv);

    constexpr std::array<std::string_view, 3> knownOptions{ "shaders", "gpu-validation", "no-vsync" };
    for (const std::string_view unknown : cli.getUnknownOptions(knownOptions))
    {
        SUFFER_LOG_WARN(RuntimeLogCategory, "Unknown CLI argument: '--{}'", unknown);
    }

    LaunchArgs args{};
    if (const auto shaders = cli.getString("shaders"))
    {
        args.shaderDirectory = *shaders;
    }
    if (cli.hasFlag("gpu-validation"))
    {
        args.enableGpuValidation = true;
    }
    if (cli.hasFlag("no-vsync"))
    {
        args.vsyncEnabled = false;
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
    const suffer::core::LogGuard logGuard{ { .appName = "runtime" } };

    const LaunchArgs args{ parseArgs(argc, argv) };

    SUFFER_LOG_INFO(RuntimeLogCategory, "Initializing runtime...");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating event bus.");
    suffer::core::Scope<suffer::core::EventBus> eventBus = suffer::core::createScope<suffer::core::EventBus>();
    SUFFER_LOG_INFO(RuntimeLogCategory, "Event bus created.");

    SUFFER_LOG_INFO(RuntimeLogCategory, "Creating job system.");
    suffer::core::Scope<suffer::core::JobSystem> jobs = suffer::core::JobSystem::create();
    SUFFER_LOG_INFO(RuntimeLogCategory, "Job system created.");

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

    suffer::client::ClientHostDesc hostDesc{
        .shaderDirectory{ args.shaderDirectory },
        .enableShaderDebug{ SUFFER_ENABLE_SHADER_DEBUG },
        .loopConfig{}
    };

    suffer::core::Scope<suffer::client::ClientHost> host = suffer::core::createScope<suffer::client::ClientHost>(
        hostDesc, *eventBus, *jobs, *platform, *window, *renderDevice, *shaderCompiler, *app);

    const int result = host->run();

    if (result != 0)
    {
        failStartup("Something went wrong while running!");
    }

    SUFFER_LOG_INFO(RuntimeLogCategory, "Shutting down runtime...");

    host.reset();
    app.reset();
    shaderCompiler.reset();
    renderDevice.reset();
    window.reset();
    platform.reset();
    jobs.reset();
    eventBus.reset();

    return result;
}
