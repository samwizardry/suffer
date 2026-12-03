add_library(suffer-rhi STATIC
    "include/suffer/rhi/IGraphicsDevice.h"
    
 "include/suffer/rhi/RHI.h" "src/pch.h" "include/suffer/rhi/IBuffer.h" "include/suffer/rhi/IShader.h" "include/suffer/rhi/IInputLayout.h" "src/RHI.cpp")

suffer_configure_module(suffer-rhi
    ALIAS suffer::rhi
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
        suffer::platform
)
