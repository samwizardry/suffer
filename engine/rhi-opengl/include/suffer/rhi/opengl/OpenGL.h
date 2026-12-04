#pragma once

// c++ std
#include <memory>

// third party
#include <suffer/core/Log.h>
#include <suffer/platform/IGLContext.h>
#include <suffer/rhi/RHI.h>

namespace suffer::rhi::opengl {

[[nodiscard]] std::unique_ptr<IGraphicsDevice> CreateGLGraphicsDevice(suffer::platform::IGLContext* context);

}
