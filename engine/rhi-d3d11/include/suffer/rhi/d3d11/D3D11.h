#pragma once

// std
#include <memory>

// deps
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::d3d11 {

[[nodiscard]] std::unique_ptr<IGraphicsDevice> CreateD3D11GraphicsDevice();

}
