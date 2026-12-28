add_library(suffer-renderer STATIC)

target_sources(suffer-renderer
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/suffer/renderer/DebugRenderer.h"
            "include/suffer/renderer/Handles.h"
            "include/suffer/renderer/Renderer2D.h"
            "include/suffer/renderer/RenderView.h"
            "include/suffer/renderer/ShaderFactory.h"
    PRIVATE
        "src/Constants.h"
        "src/DebugRenderer.cpp"
        "src/Renderer2D.cpp"
        "src/ShaderFactory.cpp"
)

suffer_configure_module(suffer-renderer
    ALIAS suffer::renderer
    PUBLIC_DEPS
        suffer::core
        suffer::rhi
)
