add_library(suffer-renderer STATIC)

target_sources(suffer-renderer
    PUBLIC
        "include/suffer/renderer/Renderer2D.h"
        "include/suffer/renderer/RenderView.h"
        "include/suffer/renderer/ShaderFactory.h"
    PRIVATE
        "src/Constants.h"
        "src/Renderer2D.cpp"
        "src/ShaderFactory.cpp"
)

suffer_configure_module(suffer-renderer
    ALIAS suffer::renderer
    PUBLIC_DEPS
        suffer::core
        suffer::rhi
)
