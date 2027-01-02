// decl
#include <suffer/client/ClientHost.h>

// std
#include <cstdint>
#include <filesystem>

// deps
#include <suffer/core/Log.h>
#include <suffer/core/Profile.h>
#include <suffer/core/Timer.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/events/Events.h>
#include <suffer/core/events/EventScope.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/core/math/Math.h>
#include <suffer/simulation/SimulationTime.h>
#include <suffer/simulation/Systems.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
#include <suffer/renderer/DebugRenderer.h>
#include <suffer/renderer/Renderer2D.h>
#include <suffer/renderer/ShaderFactory.h>
#include <suffer/client/ClientContext.h>
#include <suffer/client/FixedTimestep.h>
#include <suffer/client/IApplication.h>
#include <suffer/client/RenderTime.h>
#include <suffer/client/Systems.h>

// target
#include "Constants.h"

namespace {

struct GpuIdleGuard
{
private:
    suffer::rhi::IRenderDevice* m_renderDevice{ nullptr };

public:
    explicit GpuIdleGuard(suffer::rhi::IRenderDevice& renderDevice)
        : m_renderDevice{ &renderDevice }
    {
    }

    ~GpuIdleGuard()
    {
        if (m_renderDevice->getDevice() != nullptr)
        {
            m_renderDevice->getDevice()->waitForIdle();
        }
    }

    GpuIdleGuard(const GpuIdleGuard&) = delete;
    GpuIdleGuard& operator=(const GpuIdleGuard&) = delete;
    GpuIdleGuard(GpuIdleGuard&&) = delete;
    GpuIdleGuard& operator=(GpuIdleGuard&&) = delete;
};

}

namespace suffer::client {

ClientHost::ClientHost(const ClientHostDesc& desc,
    core::EventBus& eventBus,
    core::JobSystem& jobs,
    platform::IPlatform& platform,
    platform::IWindow& window,
    rhi::IRenderDevice& renderDevice,
    rhi::IShaderCompiler& shaderCompiler,
    IApplication& app)
    : m_desc{ desc }
    , m_eventBus{ &eventBus }
    , m_jobs{ &jobs }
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
    SUFFER_PROFILE_THREAD("MainThread");

    const GpuIdleGuard gpuIdleGuard{ *m_renderDevice };

    if (!init())
    {
        return 1;
    }

    ClientContext clientContext{
        .eventBus = *m_eventBus,
        .jobs = *m_jobs,
        .platform = *m_platform,
        .window = *m_window,
        .world = m_world
    };

    if (!m_app->onInit(clientContext))
    {
        return 1;
    }

    int exitCode = 0;
    core::Timer timer{};
    detail::FixedTimestep timestep{ m_desc.loopConfig };

    timer.start();

    while (!m_platform->shouldClose())
    {
        {
            SUFFER_PROFILE_ZONE_N("ClientHost::Frame");

            timer.tick();

            {
                SUFFER_PROFILE_ZONE_N("ClientHost::Events");
                m_platform->pollEvents();
                m_eventBus->dispatch();
            }

            RenderTime renderTime;

            {
                SUFFER_PROFILE_ZONE_N("ClientHost::FixedUpdate");
                renderTime = timestep.advance(timer.delta(), [&](const simulation::SimulationTime& simTime)
                    {
                        simulation::snapshotPreviousTransforms(m_world, *m_jobs);
                        m_world.getTime() = simTime;
                        m_app->onFixedUpdate(clientContext, simTime);
                    });
            }

            {
                SUFFER_PROFILE_ZONE_N("ClientHost::Update");
                m_app->onUpdate(clientContext, renderTime);
            }

            {
                SUFFER_PROFILE_ZONE_N("ClientHost::TransformsAndCameras");
                simulation::updateWorldTransforms(m_world, *m_jobs);
                updateInterpolatedTransforms(m_world, renderTime.interpolationAlpha, *m_jobs);
                updateCameras(m_world, m_aspectRatio);
            }

            bool frameStarted = false;
            {
                SUFFER_PROFILE_ZONE_N("ClientHost::BeginFrame");
                frameStarted = m_renderDevice->beginFrame();
            }

            if (frameStarted)
            {
                {
                    SUFFER_PROFILE_ZONE_N("ClientHost::Render");
                    if (const auto renderView = buildRenderView(m_world))
                    {
                        m_warnedNoPrimaryCamera = false;

                        m_renderer2D->beginScene(*renderView);

                        m_renderer2D->drawQuad({}, math::matTranslation(-5.0f, 0.0f, 0.0f));
                        m_renderer2D->drawQuad({}, math::matTranslation(0.0f, 0.0f, 0.0f));
                        m_renderer2D->drawQuad({}, math::matTranslation(1.0f, 1.0f, 0.0f));

                        m_debugRenderer->clear();
                        m_debugRenderer->drawGrid(10.0f, 1.0f, renderer::DebugColors::Gray);
                        m_debugRenderer->drawAxes(math::matIdentity(), 2.0f);

                        m_renderer2D->renderDebug(*m_debugRenderer, *renderView);

                        m_renderer2D->endScene(m_renderDevice->getCurrentBackBuffer());
                    }
                    else if (!m_warnedNoPrimaryCamera)
                    {
                        SUFFER_LOG_WARN(ClientHostLogCategory, "No primary camera found in World.");
                        m_warnedNoPrimaryCamera = true;
                    }
                }

                bool frameEnded = false;
                {
                    SUFFER_PROFILE_ZONE_N("ClientHost::EndFrame");
                    frameEnded = m_renderDevice->endFrame();
                }

                if (!frameEnded)
                {
                    SUFFER_LOG_FATAL(ClientHostLogCategory, "IRenderDevice::endFrame() failed. Stopping client loop.");
                    exitCode = 1;
                    break;
                }
            }
        }

        SUFFER_PROFILE_FRAME();
    }

    m_renderDevice->getDevice()->waitForIdle();
    m_app->onShutdown(clientContext);

    return exitCode;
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

    const rhi::RenderDeviceDesc& rdDesc = m_renderDevice->getDesc();
    updateAspectRatio(rdDesc.backBufferWidth, rdDesc.backBufferHeight);

    // Create 2D renderer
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

    // Events
    m_events.subscribe(this, &ClientHost::onSwapChainResize);
    m_events.subscribe(this, &ClientHost::onWindowClose);

    return true;
}

void ClientHost::updateAspectRatio(std::uint32_t width, std::uint32_t height) noexcept
{
    if (width > 0 && height > 0)
    {
        m_aspectRatio = static_cast<float>(width) / static_cast<float>(height);
    }
}

void ClientHost::onSwapChainResize(const core::SwapChainResizeEvent& event)
{
    SUFFER_LOG_DEBUG(ClientHostLogCategory, "onSwapChainResize ({}, {})", event.width, event.height);

    if (event.width == 0 || event.height == 0)
    {
        return;
    }

    if (!m_renderer2D->createRenderTargets(event.width, event.height, m_renderDevice->getDesc().swapChainFormat))
    {
        SUFFER_LOG_ERROR(ClientHostLogCategory, "Failed to create render targets for Renderer2D.");
    }

    updateAspectRatio(event.width, event.height);
}

void ClientHost::onWindowClose(const core::WindowCloseEvent& event)
{
    SUFFER_LOG_DEBUG(ClientHostLogCategory, "onWindowClose");

    if (event.windowId == m_window->getWindowId())
    {
        SUFFER_LOG_INFO(ClientHostLogCategory, "Window close requested (windowId={}).", event.windowId);
        m_platform->close();
    }
}

}
