// std
#include <memory>
#include <chrono>
#include <array>
#include <cstdint>

// deps
#include <suffer/core/Log.h>
#include <suffer/core/SlotMap.h>
#include <suffer/platform/IWindow.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/rhi/RHI.h>
#include <suffer/rhi/d3d12/D3D12.h>

using namespace suffer;

inline constexpr suffer::core::LogCategory EZLogCat{ .Name = "EZ" };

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
    windowDesc.Title = "EZfd";
    windowDesc.Width = 1280;
    windowDesc.Height = 720;
    windowDesc.WindowHints = platform::WindowHints::Resizable;
    windowDesc.GraphicsAPIHint = platform::GraphicsAPIHint::D3D12;

    auto window = pl->CreateWindow(windowDesc);
    if (!window)
    {
        SUFFER_LOG_FATAL(EZLogCat, "Failed to initialize window.");
        return 1;
    }

    auto device = rhi::d3d12::CreateDevice();
    if (!device)
    {
        SUFFER_LOG_FATAL(EZLogCat, "Failed to initialize graphics device.");
        return 1;
    }

    // Slot map
    suffer::core::SlotMap<int> sm{};
    auto h1 = sm.PushBack(1);
    auto h2 = sm.PushBack(2);
    SUFFER_LOG_INFO(EZLogCat, "{}, {}", sm.Get(h1), sm.Get(h2));
    sm.Erase(h1);
    sm.Clear();

    // set properties
    //device->SetClearColor({ 0.2f, 0.3f, 0.3f, 1.0f });
    //device->SetVSync(true);

    // VERTEX BUFFER
    //std::array<float, 28> vertices
    //{
    //     0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,  // top right
    //     0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f,  // bottom right
    //    -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f,  // bottom left
    //    -0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,  // top left
    //};

    //rhi::BufferDesc bd;
    //bd.ByteSize = sizeof(vertices);

    //auto vb = device->CreateBuffer(bd, vertices.data());

    // INDEX BUFFER

    //std::array<uint32_t, 6> indices =
    //{
    //    0, 1, 3,
    //    1, 2, 3
    //};

    //bd.ByteSize = sizeof(indices);
    //auto ib = device->CreateBuffer(bd, indices.data());

    // SHADER
    //const std::string_view vsSource = "#version 330 core\n"
    //    "layout (location = 0) in vec3 aPos;\n"
    //    "layout (location = 1) in vec4 aColor;\n"
    //    "out vec4 outColor;\n"
    //    "void main()\n"
    //    "{\n"
    //    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    //    "   outColor = aColor;\n"
    //    "}";

    //const std::string_view psSource = "#version 330 core\n"
    //    "in vec4 outColor;\n"
    //    "out vec4 FragColor;\n"
    //    "void main()\n"
    //    "{\n"
    //    "FragColor = outColor;\n"
    //    "}";

    //const rhi::ShaderDesc sd;

    //auto shader = device->CreateShader(sd, vsSource, psSource);
    //if (!shader)
    //{
    //    SUFFER_LOG_FATAL(EZLogCat, "Failed to create shader.");
    //    return 1;
    //}

    // INPUT LAYOUT
    //suffer::rhi::VertexLayout layout{};
    //layout.Elements.emplace_back(suffer::rhi::VertexElement{ .SemanticIndex = 0, .Format = suffer::rhi::Format::RGB32_FLOAT });
    //layout.Elements.emplace_back(suffer::rhi::VertexElement{ .SemanticIndex = 1, .Format = suffer::rhi::Format::RGBA32_FLOAT });
    //auto inputLayout = device->CreateInputLayout(layout);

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

        //device->BeginFrame();

        // Draw
        //device->SetShader(*shader);
        //device->SetInputLayout(*inputLayout);
        //device->SetVertexBuffer(*vb);
        //device->SetIndexBuffer(*ib);
        //device->DrawIndexed(6);

        //device->EndFrame();
    }

    core::Log::Shutdown();

    return 0;
}
