add_library(suffer-rhi-opengl STATIC
    "include/suffer/rhi/opengl/OpenGL.h"
    "src/GLGraphicsDevice.h" "src/GLGraphicsDevice.cpp"
    "src/pch.h"
    "src/GLBuffer.h" "src/GLBuffer.cpp"
    "src/GLShader.h" "src/GLShader.cpp"
    "src/GLInputLayout.h" "src/GLInputLayout.cpp"
    "src/Constants.h")

suffer_configure_module(suffer-rhi-opengl
    ALIAS suffer::rhi-opengl
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::rhi
    PRIVATE_DEPS
        glad::glad
)

target_compile_definitions(suffer-rhi-opengl PUBLIC SUFFER_WITH_OPENGL=1)
