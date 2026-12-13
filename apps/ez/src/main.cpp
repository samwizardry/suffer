// std
#include <memory>
#include <chrono>
#include <vector>
#include <cstdint>

// deps
#include <suffer/core/Log.h>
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
using Scancode = suffer::platform::Scancode;

inline constexpr suffer::core::LogCategory EZLogCategory{ .name = "EZ" };

int main()
{
    core::Log::init();
    SUFFER_LOG_INFO(EZLogCategory, "Starting ez app...");

    auto pl = platform::createPlatform();
    if (!pl)
    {
        SUFFER_LOG_FATAL(EZLogCategory, "Failed to initialize platform.");
        return 1;
    }

    platform::WindowDesc windowDesc{};
    windowDesc.title = "EZfd";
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

    rhi::RenderDeviceDesc desc{};
    desc.enableDebugRuntime = true;
    desc.enableGPUValidation = true;
    desc.logBufferLifetime = true;
    desc.enableNvrhiValidationLayer = true;
    auto rd = rhi::d3d12::createRenderDevice(desc, *window);
    if (!rd)
    {
        SUFFER_LOG_FATAL(EZLogCategory, "Failed to initialize RenderDevice.");
        return 1;
    }

    SUFFER_LOG_INFO(EZLogCategory, "Created {} RenderDevice.", rd->getRendererName());

    nvrhi::IDevice* device = rd->getDevice();

    // CommandList в NVRHI создаётся один раз и переиспользуется каждый кадр
    const nvrhi::CommandListHandle commandList = device->createCommandList();

    // Создаём по одному Framebuffer на каждый backbuffer SwapChain (0, 1, 2)
    const std::uint32_t backBufferCount = rd->getBackBufferCount();
    std::vector<nvrhi::FramebufferHandle> swapChainFramebuffers(backBufferCount);
    for (std::uint32_t i = 0; i < backBufferCount; ++i)
    {
        const nvrhi::FramebufferDesc fbDesc = nvrhi::FramebufferDesc{}
            .addColorAttachment(rd->getBackBuffer(i));
        swapChainFramebuffers[i] = device->createFramebuffer(fbDesc);
    }

    // set properties
    //device->SetClearColor({ 0.2f, 0.3f, 0.3f, 1.0f });
    //device->setVSync(true);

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

        //for (const auto& item : pl->GetEvents())
        //{
        //    if (const auto* e = std::get_if<platform::WindowResizeEvent>(&item))
        //    {
        //        SUFFER_LOG_INFO(EZLogCategory, "({}, {})", e->Width, e->Height);
        //    }
        //}

        // Update

        if (rd->beginFrame())
        {
            const std::uint32_t backBufferIndex = rd->getCurrentBackBufferIndex();
            nvrhi::IFramebuffer* framebuffer = swapChainFramebuffers[backBufferIndex];

            commandList->open();

            nvrhi::utils::ClearColorAttachment(
                commandList,
                framebuffer,
                0,
                nvrhi::Color{ 0.2f, 0.3f, 0.3f, 1.0f });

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

    core::Log::shutdown();

    return 0;
}
