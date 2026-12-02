add_library(suffer-rhi-d3d11 STATIC
    "include/suffer/rhi/d3d11/D3D11GraphicsDevice.h"
    "src/D3D11GraphicsDevice.cpp"
 "src/framework.h" "src/pch.h" "src/D3D11GraphicsDevice.h")

suffer_configure_module(suffer-rhi-d3d11
    ALIAS suffer::rhi-d3d11
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::rhi
)
