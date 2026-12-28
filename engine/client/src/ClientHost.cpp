// decl
#include <suffer/client/ClientHost.h>

// std
#include <algorithm>
#include <filesystem>

// deps
#include <suffer/core/Log.h>
#include <suffer/core/Timer.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/events/Events.h>
#include <suffer/core/events/EventScope.h>
#include <suffer/core/math/Math.h>
#include <suffer/simulation/Systems.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
#include <suffer/renderer/DebugRenderer.h>
#include <suffer/renderer/Renderer2D.h>
#include <suffer/renderer/ShaderFactory.h>
#include <suffer/client/ClientContext.h>
#include <suffer/client/IApplication.h>

// target
#include "Constants.h"
#include "Systems.h"

namespace suffer::client {

ClientHost::ClientHost(const ClientHostDesc& desc,
    core::EventBus& eventBus,
    platform::IPlatform& platform,
    platform::IWindow& window,
    rhi::IRenderDevice& renderDevice,
    rhi::IShaderCompiler& shaderCompiler,
    IApplication& app)
    : m_desc{ desc }
    , m_eventBus{ &eventBus }
    , m_platform{ &platform }
    , m_window{ &window }
    , m_renderDevice{ &renderDevice }
    , m_shaderCompiler{ &shaderCompiler }
    , m_app{ &app }
    , m_events{ eventBus }
{
}

ClientHost::~ClientHost()
{
    m_events.reset();
    m_debugRenderer.reset();
    m_renderer2D.reset();
    m_shaderFactory.reset();
}

int ClientHost::run()
{
    if (!init())
    {
        return 1;
    }

    ClientContext clientContext
    {
        .eventBus = *m_eventBus,
        .platform = *m_platform,
        .window = *m_window,
        .world = m_world
    };

    if (!m_app->onInit(clientContext))
    {
        return 1;
    }

    core::Timer timer{};
    timer.start();

    while (!m_platform->shouldClose())
    {
        timer.tick();
        const float deltaTime{ std::min(timer.deltaF(), 0.1f) };

        m_platform->pollEvents();
        m_eventBus->dispatch();

        m_app->onUpdate(clientContext, deltaTime);
        m_app->onFixedUpdate(clientContext);

        simulation::updateWorldTransforms(m_world);
        updateCameras(m_world, m_aspectRatio);

        if (m_renderDevice->beginFrame())
        {
            if (const auto renderView = buildRenderView(m_world))
            {
                m_warnedNoPrimaryCamera = false;

                m_renderer2D->beginScene(*renderView);

                m_renderer2D->drawQuad({}, math::matTranslation(-5.0f, 0.0f, 0.0f));
                m_renderer2D->drawQuad({}, math::matTranslation(0.0f, 0.0f, 0.0f));
                m_renderer2D->drawQuad({}, math::matTranslation(1.0f, 1.0f, 0.0f));

                m_debugRenderer->clear();
                m_debugRenderer->drawGrid(10.0f, 1.0f, renderer::DebugColors::Gray);

                math::float4x4 identity{};
                math::storeFloat4x4(&identity, math::matIdentity());
                m_debugRenderer->drawAxes(identity, 2.0f);

                m_renderer2D->renderDebug(*m_debugRenderer, *renderView);

                m_renderer2D->endScene(m_renderDevice->getCurrentBackBuffer());
            }
            else if (!m_warnedNoPrimaryCamera)
            {
                SUFFER_LOG_WARN(ClientHostLogCategory, "No primary camera found in World.");
                m_warnedNoPrimaryCamera = true;
            }

            (void)m_renderDevice->endFrame();
        }
    }

    m_renderDevice->getDevice()->waitForIdle();

    m_app->onShutdown(clientContext);

    return 0;
}

bool ClientHost::init()
{
    // Create shader factory
    if (!std::filesystem::is_directory(m_desc.shaderDirectory))
    {
        SUFFER_LOG_ERROR(ClientHostLogCategory, "Invalid ShaderDirectory.");
        return false;
    }

    m_shaderFactory = renderer::ShaderFactory::create(*m_renderDevice->getDevice(), *m_shaderCompiler, m_desc.shaderDirectory, m_desc.enableShaderDebug);
    if (!m_shaderFactory)
    {
        SUFFER_LOG_ERROR(ClientHostLogCategory, "Failed to create ShaderFactory.");
        return false;
    }

    // Create 2D renderer
    const rhi::RenderDeviceDesc& rdDesc = m_renderDevice->getDesc();
    m_renderer2D = renderer::Renderer2D::create(*m_renderDevice->getDevice(), *m_shaderFactory,
        rdDesc.backBufferWidth, rdDesc.backBufferHeight, rdDesc.swapChainFormat);

    if (!m_renderer2D)
    {
        SUFFER_LOG_ERROR(ClientHostLogCategory, "Failed to create Renderer2D.");
        return false;
    }

    // Create debug renderer
    m_debugRenderer = renderer::DebugRenderer::create(*m_renderDevice->getDevice(), *m_shaderFactory);
    if (!m_debugRenderer)
    {
        SUFFER_LOG_ERROR(ClientHostLogCategory, "Failed to create DebugRenderer.");
        return false;
    }

    m_aspectRatio = static_cast<float>(rdDesc.backBufferWidth) / static_cast<float>(rdDesc.backBufferHeight);

    // Events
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
        SUFFER_LOG_ERROR(ClientHostLogCategory, "Failed to create render targets for Renderer2D.");
    }

    m_aspectRatio = static_cast<float>(event.width) / static_cast<float>(event.height);
}

}
