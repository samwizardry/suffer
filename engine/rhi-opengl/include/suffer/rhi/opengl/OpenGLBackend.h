#pragma once

// std
#include <memory>

// third party
#include <suffer/platform/IGLContext.h>
#include <suffer/rhi/IGraphicsDevice.h>

namespace suffer::rhi::opengl {

[[nodiscard]] std::unique_ptr<IGraphicsDevice> CreateGLGraphicsDevice(suffer::platform::IGLContext* context);

}
