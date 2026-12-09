#pragma once

// std
#include <memory>

// deps
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::d3d12 {

[[nodiscard]] std::unique_ptr<IDevice> CreateDevice();

}
