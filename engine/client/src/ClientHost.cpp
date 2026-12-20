// decl
#include "suffer/client/ClientHost.h"

// deps
#include <suffer/core/Log.h>
#include <suffer/core/Timer.h>
#include <suffer/core/EventBus.h>
#include <suffer/core/EventScope.h>
#include <suffer/core/Events.h>
#include <suffer/core/MathMatrix.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
#include <suffer/renderer/Renderer2D.h>
#include <suffer/renderer/Camera.h>

namespace {

inline constexpr suffer::core::LogCategory ClientHostLogCategory{ .name = "ClientHost" };

}

namespace suffer::client {

ClientHost::ClientHost(core::EventBus& eventBus,
    platform::IPlatform& platform,
    platform::IWindow& window,
    rhi::RenderDevice& renderDevice,
    rhi::IShaderCompiler& shaderCompiler)
    : m_eventBus{ &eventBus }
    , m_platform{ &platform }
    , m_window{ &window }
    , m_renderDevice{ &renderDevice }
    , m_shaderCompiler{ &shaderCompiler }
    , m_events{ eventBus }
{
    m_events.subscribe(this, &ClientHost::onResize);
}

ClientHost::~ClientHost()
{
    m_events.reset();

    delete m_renderer2D;
}

int ClientHost::run()
{
    // Compile and create shaders
    {
        rhi::CompiledShader compiledVS;

        if (!m_shaderCompiler->compileShader("K:/source/suffer/shaders/color_vs.hlsl", "main", "vs_6_2", true, compiledVS))
        {
            return 1;
        }

        rhi::CompiledShader compiledPS;
        if (!m_shaderCompiler->compileShader("K:/source/suffer/shaders/color_ps.hlsl", "main", "ps_6_2", true, compiledPS))
        {
            return 1;
        }

        m_shaders.colorVS = m_renderDevice->getDevice()->createShader(nvrhi::ShaderDesc{}
            .setShaderType(nvrhi::ShaderType::Vertex)
            .setDebugName("Color Vertex Shader"),
            compiledVS.bytecode.data(),
            compiledVS.bytecode.size());

        m_shaders.colorPS = m_renderDevice->getDevice()->createShader(nvrhi::ShaderDesc{}
            .setShaderType(nvrhi::ShaderType::Pixel)
            .setDebugName("Color Pixel Shader"),
            compiledPS.bytecode.data(),
            compiledPS.bytecode.size());
    }

    core::Timer timer{};

    m_renderer2D = new renderer::Renderer2D{ *m_renderDevice->getDevice(), m_shaders,
        m_renderDevice->getDesc().backBufferWidth, m_renderDevice->getDesc().backBufferHeight, m_renderDevice->getDesc().swapChainFormat };

    renderer::Camera camera{
        renderer::ProjectionType::Perspective,
        static_cast<float>(m_renderDevice->getDesc().backBufferWidth),
        static_cast<float>(m_renderDevice->getDesc().backBufferHeight)
    };

    timer.start();

    auto keyboard = m_platform->getKeyboard();
    auto mouse = m_platform->getMouse();

    while (!m_platform->shouldClose())
    {
        timer.tick();

        m_platform->pollEvents();
        m_eventBus->dispatch();

        camera.update(static_cast<float>(timer.delta()), m_platform->getKeyboard(), m_platform->getMouse());

        if (m_renderDevice->beginFrame())
        {
            m_renderer2D->beginScene(camera);

            m_renderer2D->drawQuad({}, math::matTranslation(-5.0f, 0.0f, 0.0f));
            m_renderer2D->drawQuad({}, math::matTranslation(0.0f, 0.0f, 0.0f));
            m_renderer2D->drawQuad({}, math::matTranslation(1.0f, 1.0f, 0.0f));

            m_renderer2D->endScene(m_renderDevice->getCurrentBackBuffer());

            (void)m_renderDevice->endFrame();
        }
    }

    m_renderDevice->getDevice()->waitForIdle();

    return 0;
}

void ClientHost::onResize(const core::SwapChainResizeEvent& event)
{
    SUFFER_LOG_DEBUG(ClientHostLogCategory, "onResize ({}, {})", event.width, event.height);
    m_renderer2D->createRenderTargets(event.width, event.height, m_renderDevice->getDesc().swapChainFormat);
}

}
