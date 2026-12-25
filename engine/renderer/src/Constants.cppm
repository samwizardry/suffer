export module suffer.renderer.constants;

export import suffer.core.log;

export namespace suffer::renderer {

inline constexpr suffer::core::LogCategory RendererLogCategory{ .name = "Renderer" };
inline constexpr suffer::core::LogCategory Renderer2DLogCategory{ .name = "Renderer2D" };
inline constexpr suffer::core::LogCategory ShaderFactoryLogCategory{ .name = "ShaderFactory" };

}
