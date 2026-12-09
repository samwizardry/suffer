// declt
#include <suffer/client/ClientHost.h>

// std
#include <chrono>
#include <thread>

// deps
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

namespace suffer::client {

ClientHost::ClientHost(platform::IPlatform& platform, platform::IWindow& window, rhi::IGraphicsContext& context)
    : m_Platform{ &platform }
    , m_Window{ &window }
    , m_Context{ &context }
{
}

void ClientHost::Run()
{
    while (!m_Platform->ShouldClose()) {
        m_Platform->PollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds(16));

        // Update

        //m_Device->BeginFrame();

        // Draw

        //m_Device->EndFrame();
    }
}

}
