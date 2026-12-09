#pragma once

// deps
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/RHI.h>

namespace suffer::client {

class ClientHost
{
public:
    ClientHost(platform::IPlatform& platform, platform::IWindow& window, rhi::IGraphicsContext& context);

    void Run();

private:
    platform::IPlatform* m_Platform;
    platform::IWindow* m_Window;
    rhi::IGraphicsContext* m_Context;
};

}
