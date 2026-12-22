add_library(suffer-renderer STATIC
    "src/pch.h"
    "src/Constants.h"
    "include/suffer/renderer/Camera.h" "src/Camera.cpp"
    "include/suffer/renderer/Renderer2D.h" "src/Renderer2D.cpp"
    "include/suffer/renderer/ShaderFactory.h" "src/ShaderFactory.cpp"
)

suffer_configure_module(suffer-renderer
    ALIAS suffer::renderer
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
        suffer::rhi
)
