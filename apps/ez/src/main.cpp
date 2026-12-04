// std
#include <memory>
#include <chrono>

// third party
#include <suffer/core/Log.h>
#include <suffer/platform/IWindow.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/rhi/opengl/OpenGL.h>

#if defined(SUFFER_WITH_OPENGL)
#endif

using namespace suffer;

inline constexpr suffer::core::LogCategory EZLogCat{ "EZ", suffer::core::LogLevel::Verbose };

int main()
{
    core::Log::Init();
    SUFFER_LOG_INFO(EZLogCat, "Starting ez app...");

    auto pl = platform::CreatePlatform();
    if (!pl)
    {
        SUFFER_LOG_FATAL(EZLogCat, "Failed to initialize platform.");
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
        SUFFER_LOG_FATAL(EZLogCat, "Failed to initialize window.");
        return 1;
    }

    auto device = rhi::opengl::CreateGLGraphicsDevice(window->GetGLContext());
    if (!device)
    {
        SUFFER_LOG_FATAL(EZLogCat, "Failed to initialize graphics device.");
        return 1;
    }

    // set properties
    device->SetClearColor({ 0.2f, 0.3f, 0.3f, 1.0f });
    device->SetVSync(false);

    // VERTEX BUFFER
    float vertices[] =
    {
         0.5f,  0.5f, 0.0f,  // top right
         0.5f, -0.5f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f,  // bottom left
        -0.5f,  0.5f, 0.0f   // top left
    };

    rhi::BufferDesc bd;
    bd.ByteSize = sizeof(vertices);

    auto vb = device->CreateBuffer(bd, vertices);

    // INDEX BUFFER

    unsigned int indices[] =
    {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3    // second triangle
    };

    bd.ByteSize = sizeof(indices);
    auto ib = device->CreateBuffer(bd, indices);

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
    if (!shader)
    {
        SUFFER_LOG_FATAL(EZLogCat, "Failed to create shader.");
        return 1;
    }

    // INPUT LAYOUT
    auto inputLayout = device->CreateInputLayout();

    int frameCount = 0;
    double elapsed = 0.0;

    auto lastTime = std::chrono::system_clock::now();

    while (!pl->ShouldClose()) {
        ++frameCount;

        auto now = std::chrono::system_clock::now();
        auto delta = std::chrono::duration<double>{ now - lastTime }.count();
        lastTime = now;

        elapsed += delta;
        if (elapsed >= 1.0)
        {
            SUFFER_LOG_INFO(EZLogCat, "FPS: {}", frameCount);
            elapsed -= 1.0;
            frameCount = 0;
        }

        pl->PollEvents();

        // Update

        device->BeginFrame();

        // Draw
        device->SetShader(*shader);
        device->SetInputLayout(*inputLayout);
        device->SetVertexBuffer(*vb);
        device->SetIndexBuffer(*ib);
        device->DrawIndexed(6);

        device->EndFrame();
    }

    core::Log::Shutdown();

    return 0;
}
