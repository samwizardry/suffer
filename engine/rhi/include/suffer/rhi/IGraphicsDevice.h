#pragma once

// current target
#include "RHI.h"

namespace suffer::rhi {

class IGraphicsDevice
{
public:
    virtual ~IGraphicsDevice();
    IGraphicsDevice(const IGraphicsDevice&) = delete;
    IGraphicsDevice& operator=(const IGraphicsDevice&) = delete;
    IGraphicsDevice(IGraphicsDevice&&) = delete;
    IGraphicsDevice& operator=(IGraphicsDevice&&) = delete;

    virtual void SetClearColor(const suffer::rhi::Color& color) = 0;
    virtual void SetVSync(bool enabled) = 0;

    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;

protected:
    IGraphicsDevice() = default;
};

}
