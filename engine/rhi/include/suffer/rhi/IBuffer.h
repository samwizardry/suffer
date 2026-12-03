#pragma once

// current target
#include "RHI.h"

namespace suffer::rhi {

class IBuffer
{
public:
    virtual ~IBuffer() = default;
    IBuffer(const IBuffer&) = delete;
    IBuffer& operator=(const IBuffer&) = delete;
    IBuffer(IBuffer&&) = delete;
    IBuffer& operator=(IBuffer&&) = delete;

protected:
    IBuffer() = default;
};

}
