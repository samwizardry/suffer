add_library(suffer-glad STATIC
    "third_party/glad/src/gl.c"
    "third_party/glad/include/glad/gl.h"
    "third_party/glad/include/KHR/khrplatform.h"
)

target_include_directories(suffer-glad SYSTEM PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/third_party/glad/include"
)

add_library(suffer-rhi-opengl STATIC
    "include/suffer/rhi/opengl/OpenGLBackend.h"
    "src/GLGraphicsDevice.h" "src/GLGraphicsDevice.cpp"
    "src/pch.h"
 "src/GLBuffer.h" "src/GLBuffer.cpp" "src/GLShader.h" "src/GLShader.cpp" "src/GLInputLayout.h" "src/GLInputLayout.cpp")

suffer_configure_module(suffer-rhi-opengl
    ALIAS suffer::rhi-opengl
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::rhi
    PRIVATE_DEPS
        suffer-glad
)
