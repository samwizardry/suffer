#pragma once

// current target
#include "RHI.h"

namespace suffer::rhi {

class IInputLayout
{
public:
    virtual ~IInputLayout() = default;
    IInputLayout(const IInputLayout&) = delete;
    IInputLayout& operator=(const IInputLayout&) = delete;
    IInputLayout(IInputLayout&&) = delete;
    IInputLayout& operator=(IInputLayout&&) = delete;

protected:
    IInputLayout() = default;
};

}
