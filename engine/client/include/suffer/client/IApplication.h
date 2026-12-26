#pragma once

#include <suffer/client/ClientContext.h>

namespace suffer::client {

class IApplication
{
public:
    virtual ~IApplication() = default;
    IApplication(const IApplication&) = delete;
    IApplication& operator=(const IApplication&) = delete;
    IApplication(IApplication&&) = delete;
    IApplication& operator=(IApplication&&) = delete;

    [[nodiscard]] virtual bool onInit(ClientContext& context) = 0;
    virtual void onUpdate(ClientContext& context, float deltaTime) = 0;
    virtual void onFixedUpdate(ClientContext& context) = 0;
    virtual void onShutdown(ClientContext& context) = 0;

protected:
    IApplication() = default;
};

} // namespace suffer::client
