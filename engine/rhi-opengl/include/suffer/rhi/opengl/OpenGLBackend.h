#pragma once

// std
#include <memory>

// third party
#include <suffer/platform/IWindow.h>
#include <suffer/rhi/IGraphicsDevice.h>

namespace suffer::rhi::opengl {

[[nodiscard]] std::unique_ptr<IGraphicsDevice> CreateGLGraphicsDevice(const suffer::platform::IWindow& window);

}
