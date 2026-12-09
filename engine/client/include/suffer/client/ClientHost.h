#pragma once

// deps
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

namespace suffer::client {

class ClientHost
{
public:
    ClientHost(platform::IPlatform& platform, platform::IWindow& window, rhi::IDevice& device);

    void Run();

private:
    platform::IPlatform* m_Platform;
    platform::IWindow* m_Window;
    rhi::IDevice* m_Device;
};

}
