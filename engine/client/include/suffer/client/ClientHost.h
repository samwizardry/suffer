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
    ~ClientHost();

    ClientHost(const ClientHost&) = delete;
    ClientHost operator=(const ClientHost&) = delete;
    ClientHost(ClientHost&&) = delete;
    ClientHost operator=(ClientHost&&) = delete;

    void run();

private:
    platform::IPlatform* m_platform;
    platform::IWindow* m_window;
    rhi::RenderDevice* m_device;
};

}
