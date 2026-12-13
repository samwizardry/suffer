// declt
#include <suffer/client/ClientHost.h>

// deps
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

namespace suffer::client {

ClientHost::ClientHost(platform::IPlatform& platform, platform::IWindow& window, rhi::RenderDevice& device)
    : m_platform{ &platform }
    , m_window{ &window }
    , m_device{ &device }
{
}

ClientHost::~ClientHost()
{
    m_device = nullptr;
    m_window = nullptr;
    m_platform = nullptr;
}

void ClientHost::run()
{
    while (!m_platform->ShouldClose()) {
        m_platform->PollEvents();

        // Update

        //m_device->BeginFrame();

        // Draw

        //m_device->EndFrame();
    }
}

}
