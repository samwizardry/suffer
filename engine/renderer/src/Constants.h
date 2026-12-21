#pragma once

// deps
#include <suffer/core/Log.h>

namespace suffer::renderer {

inline constexpr suffer::core::LogCategory RendererLogCategory{ .name = "Renderer" };
inline constexpr suffer::core::LogCategory Renderer2DLogCategory{ .name = "Renderer2D" };
inline constexpr suffer::core::LogCategory ShaderFactoryLogCategory{ .name = "ShaderFactory" };

}
