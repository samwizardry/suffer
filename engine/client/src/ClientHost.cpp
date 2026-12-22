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

// target
#include "suffer/client/ClientContext.h"
#include "suffer/client/IApplication.h"
#include "Constants.h"

namespace suffer::client {

ClientHost::ClientHost(core::EventBus& eventBus,
    platform::IPlatform& platform,
    platform::IWindow& window,
    rhi::RenderDevice& renderDevice,
    rhi::IShaderCompiler& shaderCompiler,
    IApplication& application)
    : m_eventBus{ &eventBus }
    , m_platform{ &platform }
    , m_window{ &window }
    , m_renderDevice{ &renderDevice }
    , m_shaderCompiler{ &shaderCompiler }
    , m_application{ &application }
    , m_shaderFactory{ *m_renderDevice->getDevice(), *m_shaderCompiler, "K:/source/suffer/shaders" }
    , m_events{ eventBus }
{
}

ClientHost::~ClientHost()
{
    m_events.reset();
    m_renderer2D.reset();
}

int ClientHost::run()
{
    if (!init())
    {
        return 1;
    }

    renderer::Camera camera{
        renderer::ProjectionType::Perspective,
        static_cast<float>(m_renderDevice->getDesc().backBufferWidth),
        static_cast<float>(m_renderDevice->getDesc().backBufferHeight)
    };

    ClientContext clientContext{};

    if (!m_application->onInit(clientContext))
    {
        return 1;
    }

    core::Timer timer{};
    timer.start();

    while (!m_platform->shouldClose())
    {
        timer.tick();
        const auto deltaTime = static_cast<float>(timer.delta());

        m_platform->pollEvents();
        m_eventBus->dispatch();

        camera.update(deltaTime, m_platform->getKeyboard(), m_platform->getMouse());

        m_application->onUpdate(clientContext, deltaTime);
        m_application->onFixedUpdate(clientContext);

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

    m_application->onShutdown(clientContext);

    return 0;
}

bool ClientHost::init()
{
    const rhi::RenderDeviceDesc& rdDesc = m_renderDevice->getDesc();
    m_renderer2D = renderer::Renderer2D::create(*m_renderDevice->getDevice(), m_shaderFactory,
        rdDesc.backBufferWidth, rdDesc.backBufferHeight, rdDesc.swapChainFormat);

    if (!m_renderer2D)
    {
        SUFFER_LOG_ERROR(ClientHostLogCategory, "Renderer2D creation failed.");
        return false;
    }

    m_events.subscribe(this, &ClientHost::onResize);

    return true;
}

void ClientHost::onResize(const core::SwapChainResizeEvent& event)
{
    SUFFER_LOG_DEBUG(ClientHostLogCategory, "onResize ({}, {})", event.width, event.height);

    if (event.width == 0 || event.height == 0)
    {
        return;
    }

    if (!m_renderer2D->createRenderTargets(event.width, event.height, m_renderDevice->getDesc().swapChainFormat))
    {
        SUFFER_LOG_ERROR(ClientHostLogCategory, "Failed to create render targets for Renderer2D");
    }
}

}
