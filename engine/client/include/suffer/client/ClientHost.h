#pragma once

// deps
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

namespace suffer::client {

class ClientHost
{
public:
    ClientHost(platform::IPlatform& platform, platform::IWindow& window, rhi::RenderDevice& device);

    void Run();

private:
    platform::IPlatform* m_Platform;
    platform::IWindow* m_Window;
    rhi::RenderDevice* m_Device;
};

}
