#pragma once

#include <suffer/core/Log.h>

namespace suffer::renderer {

inline constexpr core::LogCategory RendererLogCategory{ .name = "Renderer" };
inline constexpr core::LogCategory Renderer2DLogCategory{ .name = "Renderer2D" };
inline constexpr core::LogCategory DebugRendererLogCategory{ .name = "DebugRenderer" };
inline constexpr core::LogCategory ShaderFactoryLogCategory{ .name = "ShaderFactory" };

} // namespace suffer::renderer
