add_library(suffer-renderer STATIC)

target_sources(suffer-renderer
    PUBLIC
        FILE_SET public_renderer_modules
        TYPE CXX_MODULES
        BASE_DIRS include
        FILES
            "include/suffer/renderer/Renderer2D.cppm"
            "include/suffer/renderer/RenderView.cppm"
            "include/suffer/renderer/ShaderFactory.cppm"
    PRIVATE
        FILE_SET private_renderer_modules
        TYPE CXX_MODULES
        BASE_DIRS src
        FILES
            "src/Constants.cppm"
    PRIVATE
        "src/Renderer2D.cpp"
        "src/ShaderFactory.cpp"
)

suffer_configure_module(suffer-renderer
    ALIAS suffer::renderer
    PUBLIC_DEPS
        suffer::core
        suffer::rhi
)

set_property(TARGET suffer-renderer PROPERTY CXX_MODULE_STD ON)
