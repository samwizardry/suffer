#pragma once

// deps
#include <suffer/core/Core.h>
#include <suffer/core/EventBus.h>
#include <suffer/core/EventScope.h>
#include <suffer/core/Events.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
#include <suffer/renderer/ShaderFactory.h>
#include <suffer/renderer/Renderer2D.h>

// target
#include "IApplication.h"

namespace suffer::client {

class ClientHost
{
private:
    // Получаемые platform specific поля
    core::EventBus* m_eventBus;
    platform::IPlatform* m_platform;
    platform::IWindow* m_window;
    rhi::RenderDevice* m_renderDevice;
    rhi::IShaderCompiler* m_shaderCompiler;

    // Экземпляр приложения
    IApplication* m_application;

    // Эти поля создает сам ClientHost и владеет ими
    renderer::ShaderFactory m_shaderFactory;
    core::Scope<renderer::Renderer2D> m_renderer2D;

    core::EventScope m_events;

public:
    ClientHost(core::EventBus& eventBus,
        platform::IPlatform& platform,
        platform::IWindow& window,
        rhi::RenderDevice& renderDevice,
        rhi::IShaderCompiler& shaderCompiler,
        IApplication& application);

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
