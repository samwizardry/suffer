#pragma once

// c++ std
#include <memory>

// third party
#include <suffer/rhi/IGraphicsDevice.h>

namespace suffer::rhi::d3d11 {

[[nodiscard]] std::unique_ptr<IGraphicsDevice> CreateD3D11GraphicsDevice();

}
