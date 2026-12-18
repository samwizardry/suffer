add_library(suffer-renderer STATIC
    "src/pch.h"
    "src/Constants.h"
 "include/suffer/renderer/Camera.h" "src/Camera.cpp")

suffer_configure_module(suffer-renderer
    ALIAS suffer::renderer
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
        suffer::rhi
)
