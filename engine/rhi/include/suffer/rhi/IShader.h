#pragma once

// current target
#include "RHI.h"

namespace suffer::rhi {

class IShader
{
public:
    virtual ~IShader() = default;
    IShader(const IShader&) = delete;
    IShader& operator=(const IShader&) = delete;
    IShader(IShader&&) = delete;
    IShader& operator=(IShader&&) = delete;

protected:
    IShader() = default;
};

}
