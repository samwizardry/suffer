module;

#include <entt/entt.hpp>

export module suffer.client.clienthost;

import std;

export import suffer.core;
export import suffer.core.eventbus;
export import suffer.core.events;

export import suffer.platform;
export import suffer.platform.window;

export import suffer.rhi;
export import suffer.renderer.shaderfactory;
export import suffer.renderer.renderer2D;

export import suffer.client.application;

export namespace suffer::client {

struct ClientHostDesc
{
    std::filesystem::path shaderDirectory;
    bool enableShaderDebug = false;
};

class ClientHost
{
private:
    // Получаемые platform specific поля
    ClientHostDesc m_desc;
    core::EventBus* m_eventBus;
    platform::IPlatform* m_platform;
    platform::IWindow* m_window;
    rhi::RenderDevice* m_renderDevice;
    rhi::IShaderCompiler* m_shaderCompiler;
    IApplication* m_app;

    // Эти поля создает сам ClientHost и владеет ими
    core::Scope<renderer::ShaderFactory> m_shaderFactory;
    core::Scope<renderer::Renderer2D> m_renderer2D;

    // Fields
    simulation::World m_world{};
    core::EventScope m_events{ *m_eventBus };

    float m_aspectRatio{ 16.0f / 9.0f };
    bool m_warnedNoPrimaryCamera{ false };


public:
    ClientHost(const ClientHostDesc& desc,
        core::EventBus& eventBus,
        platform::IPlatform& platform,
        platform::IWindow& window,
        rhi::RenderDevice& renderDevice,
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

    void onResize(const core::SwapChainResizeEvent& event);
};

}
