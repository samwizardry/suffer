#pragma once

#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/IGraphicsDevice.h>

namespace suffer::client {

class ClientHost
{
public:
    ClientHost(platform::IPlatform& platform, platform::IWindow& window, rhi::IGraphicsDevice& graphicsDevice);

    void Run();

private:
    platform::IPlatform& m_Platform;
    platform::IWindow& m_Window;
    rhi::IGraphicsDevice& m_GraphicsDevice;
};

} // namespace suffer::client
