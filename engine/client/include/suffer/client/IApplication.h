#pragma once

// deps
#include <suffer/simulation/SimulationTime.h>
#include <suffer/client/ClientContext.h>
#include <suffer/client/RenderTime.h>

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
    virtual void onUpdate(ClientContext& context, const RenderTime& time) = 0;
    virtual void onFixedUpdate(ClientContext& context, const simulation::SimulationTime& time) = 0;
    virtual void onShutdown(ClientContext& context) = 0;

protected:
    IApplication() = default;
};

}
