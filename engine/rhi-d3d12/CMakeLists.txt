add_library(suffer-rhi-d3d12 STATIC
    "include/suffer/rhi/d3d12/D3D12.h"
    "src/framework.h" "src/pch.h"
    "src/D3D12Device.h" "src/D3D12Device.cpp")

suffer_configure_module(suffer-rhi-d3d12
    ALIAS suffer::rhi-d3d12
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::rhi
)

target_compile_definitions(suffer-rhi-d3d12 PUBLIC SUFFER_WITH_D3D12=1)
