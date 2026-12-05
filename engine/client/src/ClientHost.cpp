// declaration
#include <suffer/client/ClientHost.h>

// c++ std
#include <chrono>
#include <thread>

// third party
#include <suffer/core/Log.h>

namespace suffer::client {

ClientHost::ClientHost(platform::IPlatform& platform, platform::IWindow& window, rhi::IGraphicsDevice& graphicsDevice)
    : m_Platform{ &platform }
    , m_Window{ &window }
    , m_GraphicsDevice{ &graphicsDevice }
{
}

void ClientHost::Run()
{
    while (!m_Platform->ShouldClose()) {
        m_Platform->PollEvents();
        std::this_thread::sleep_for(std::chrono::milliseconds(16));

        // Update

        m_GraphicsDevice->BeginFrame();

        // Draw

        m_GraphicsDevice->EndFrame();
    }
}

}
