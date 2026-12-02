#include <suffer/client/ClientHost.h>
#include <suffer/core/Log.h>

#include <chrono>
#include <thread>

namespace suffer::client {

ClientHost::ClientHost(platform::IPlatform& platform, platform::IWindow& window, rhi::IGraphicsDevice& graphicsDevice)
    : m_Platform{ platform }
    , m_Window{ window }
    , m_GraphicsDevice{ graphicsDevice }
{
}

void ClientHost::Run()
{
    core::Log::Info("ClientHost started");

    while (!m_Platform.ShouldClose()) {
        m_Platform.PollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds(16));

        // Update

        m_GraphicsDevice.BeginFrame();

        // Draw

        m_GraphicsDevice.EndFrame();
    }

    core::Log::Info("ClientHost stopped");
}

}
