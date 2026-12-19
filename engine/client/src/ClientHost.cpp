// decl
#include "suffer/client/ClientHost.h"

// deps
#include <suffer/core/EventBus.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

namespace suffer::client {

ClientHost::ClientHost(core::EventBus& eventBus,
    platform::IPlatform& platform,
    platform::IWindow& window,
    rhi::RenderDevice& device,
    rhi::IShaderCompiler& shaderCompiler)
    : m_eventBus{ &eventBus }
    , m_platform{ &platform }
    , m_window{ &window }
    , m_device{ &device }
    , m_shaderCompiler{ &shaderCompiler }
{
}

void ClientHost::run()
{
    while (!m_platform->shouldClose()) {
        m_platform->pollEvents();
        m_eventBus->dispatch();

        // Update

        //m_device->BeginFrame();

        // Draw

        //m_device->EndFrame();
    }
}

}
