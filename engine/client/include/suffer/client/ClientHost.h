#pragma once

// deps
#include <suffer/core/EventBus.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

namespace suffer::client {

class ClientHost
{
public:
    ClientHost(core::EventBus& eventBus,
        platform::IPlatform& platform,
        platform::IWindow& window,
        rhi::RenderDevice& device,
        rhi::IShaderCompiler& shaderCompiler);
    ~ClientHost() = default;

    ClientHost(const ClientHost&) = delete;
    ClientHost& operator=(const ClientHost&) = delete;
    ClientHost(ClientHost&&) = delete;

    ClientHost& operator=(ClientHost&&) = delete;

    void run();

private:
    core::EventBus* m_eventBus;
    platform::IPlatform* m_platform;
    platform::IWindow* m_window;
    rhi::RenderDevice* m_device;
    rhi::IShaderCompiler* m_shaderCompiler;
};

}
