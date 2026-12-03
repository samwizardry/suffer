// std
#include <memory>
#include <chrono>

// third party
#include <suffer/core/Log.h>
#include <suffer/platform/IWindow.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/rhi/IGraphicsDevice.h>
#include <suffer/rhi/opengl/OpenGLBackend.h>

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

    auto device = rhi::opengl::CreateGLGraphicsDevice(window->GetGLContext());
    if (!device)
    {
        core::Log::Info("Failed to initialize graphics device.");
        return 1;
    }

    // set properties
    device->SetClearColor({ 0.2f, 0.3f, 0.3f, 1.0f });
    device->SetVSync(true);

    // VERTEX BUFFER
    float vertices[] =
    {
        -0.5f, -0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
         0.0f,  0.5f, 0.0f
    };

    rhi::BufferDesc bd;
    bd.ByteSize = sizeof(vertices);

    auto vb = device->CreateBuffer(bd, vertices);

    // SHADER
    std::string_view vsSource = "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main()\n"
        "{\n"
        "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
        "}";

    std::string_view psSource = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
        "}";

    rhi::ShaderDesc sd;

    auto shader = device->CreateShader(sd, vsSource, psSource);

    // INPUT LAYOUT
    auto inputLayout = device->CreateInputLayout();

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
        device->SetShader(*shader);
        device->SetInputLayout(*inputLayout);
        device->SetVertexBuffer(*vb);
        device->Draw(3);

        device->EndFrame();
    }

    core::Log::Info("ClientHost stopped");

    return 0;
}
