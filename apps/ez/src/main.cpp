// std
#include <memory>
#include <chrono>

// third party
#include <suffer/core/Log.h>
#include <suffer/platform/IWindow.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/rhi/IGraphicsDevice.h>
#include <suffer/rhi/opengl/GLGraphicsDevice.h>

using namespace suffer;

int main()
{
    core::Log::Info("Starting ez runtime...");

    auto pl = platform::CreatePlatform();
    if (!pl)
    {
        core::Log::Info("Failed to initialize platform.");
        return 1;
    }

    platform::WindowDesc windowDesc{};
    windowDesc.Title = "EZ";
    windowDesc.Width = 1280;
    windowDesc.Height = 720;
    windowDesc.WindowHints = platform::WindowHints::Resizable;
    windowDesc.GraphicsAPIHint = platform::GraphicsAPIHint::OpenGL;

    auto window = pl->CreateWindow(windowDesc);
    if (!window)
    {
        core::Log::Info("Failed to initialize window.");
        return 1;
    }

    auto device = rhi::opengl::CreateGLGraphicsDevice(*window);
    if (!device)
    {
        core::Log::Info("Failed to initialize graphics device.");
        return 1;
    }

    device->SetClearColor({ 0.2f, 0.3f, 0.3f, 1.0f });
    device->SetVSync(true);

    core::Log::Info("ClientHost started");

    auto lastTime = std::chrono::system_clock::now();
    while (!pl->ShouldClose()) {
        auto now = std::chrono::system_clock::now();
        auto delta = std::chrono::duration<double>{ now - lastTime }.count();
        lastTime = now;

        pl->PollEvents();

        // Update

        device->BeginFrame();

        // Draw

        device->EndFrame();
    }

    core::Log::Info("ClientHost stopped");

    return 0;
}
