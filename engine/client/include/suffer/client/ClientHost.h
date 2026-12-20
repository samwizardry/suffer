#pragma once

// deps
#include <suffer/core/EventBus.h>
#include <suffer/core/EventScope.h>
#include <suffer/core/Events.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>
#include <suffer/renderer/Renderer2D.h>

namespace suffer::client {

class ClientHost
{
private:
    core::EventBus* m_eventBus;
    platform::IPlatform* m_platform;
    platform::IWindow* m_window;
    rhi::RenderDevice* m_renderDevice;
    rhi::IShaderCompiler* m_shaderCompiler;

    rhi::Shaders m_shaders{};

    renderer::Renderer2D* m_renderer2D{ nullptr };

    core::EventScope m_events;

public:
    ClientHost(core::EventBus& eventBus,
        platform::IPlatform& platform,
        platform::IWindow& window,
        rhi::RenderDevice& renderDevice,
        rhi::IShaderCompiler& shaderCompiler);

    ~ClientHost();

    ClientHost(const ClientHost&) = delete;
    ClientHost& operator=(const ClientHost&) = delete;
    ClientHost(ClientHost&&) = delete;
    ClientHost& operator=(ClientHost&&) = delete;

    [[nodiscard]] int run();

private:
    void onResize(const core::SwapChainResizeEvent& event);
};

}
