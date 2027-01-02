#pragma once

// std
#include <cstdint>
#include <filesystem>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/events/Events.h>
#include <suffer/core/events/EventScope.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/simulation/World.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
#include <suffer/renderer/DebugRenderer.h>
#include <suffer/renderer/Renderer2D.h>
#include <suffer/renderer/ShaderFactory.h>
#include <suffer/client/FixedTimestep.h>
#include <suffer/client/IApplication.h>

namespace suffer::client {

struct ClientHostDesc
{
    std::filesystem::path shaderDirectory;
    bool enableShaderDebug = false;

    ClientLoopConfig loopConfig;
};

class ClientHost
{
private:
    // Получаемые platform specific поля
    ClientHostDesc m_desc;
    core::EventBus* m_eventBus;
    core::JobSystem* m_jobs;
    platform::IPlatform* m_platform;
    platform::IWindow* m_window;
    rhi::IRenderDevice* m_renderDevice;
    rhi::IShaderCompiler* m_shaderCompiler;
    IApplication* m_app;

    // Эти поля создает сам ClientHost и владеет ими
    core::Scope<renderer::ShaderFactory> m_shaderFactory;
    core::Scope<renderer::Renderer2D> m_renderer2D;
    core::Scope<renderer::DebugRenderer> m_debugRenderer;

    // Fields
    simulation::World m_world{};
    core::EventScope m_events;

    float m_aspectRatio{ 16.0f / 9.0f };
    bool m_warnedNoPrimaryCamera{ false };

public:
    ClientHost(const ClientHostDesc& desc,
        core::EventBus& eventBus,
        core::JobSystem& jobs,
        platform::IPlatform& platform,
        platform::IWindow& window,
        rhi::IRenderDevice& renderDevice,
        rhi::IShaderCompiler& shaderCompiler,
        IApplication& app);

    ~ClientHost();

    ClientHost(const ClientHost&) = delete;
    ClientHost& operator=(const ClientHost&) = delete;
    ClientHost(ClientHost&&) = delete;
    ClientHost& operator=(ClientHost&&) = delete;

    [[nodiscard]] int run();

private:
    [[nodiscard]] bool init();

    void updateAspectRatio(std::uint32_t width, std::uint32_t height) noexcept;

    void onWindowClose(const core::WindowCloseEvent& event);
    void onSwapChainResize(const core::SwapChainResizeEvent& event);
};

}
