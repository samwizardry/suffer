find_package(nvrhi CONFIG REQUIRED)
find_package(directx-headers CONFIG REQUIRED)
find_package(directx12-agility CONFIG REQUIRED)
find_package(directx-dxc CONFIG REQUIRED)

add_library(suffer-rhi-d3d12 STATIC)

target_sources(suffer-rhi-d3d12
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/suffer/rhi/d3d12/D3D12.h"
    PRIVATE
        "src/Constants.h"
        "src/Utils.h"
        "src/D3D12RenderDevice.cpp"
        "src/D3D12ShaderCompiler.cpp"
 "src/D3D12RenderDevice.h" "src/D3D12ShaderCompiler.h")

suffer_configure_module(suffer-rhi-d3d12
    ALIAS suffer::rhi-d3d12
    PUBLIC_DEPS
        suffer::rhi
    PRIVATE_DEPS
        nvrhi_d3d12
        Microsoft::DirectX-Headers
        Microsoft::DirectX-Guids
        Microsoft::DirectX12-Agility
        Microsoft::DirectXShaderCompiler
        d3d12
        dxgi
        dxguid
)

if(NOT directx-headers_VERSION_MINOR)
    message(FATAL_ERROR "Failed to determine D3D12 Agility SDK version from directx-headers")
endif()

target_compile_definitions(suffer-rhi-d3d12 PUBLIC
    SUFFER_WITH_D3D12=1
    SUFFER_D3D12_SDK_VERSION=${directx-headers_VERSION_MINOR}
)

set_target_properties(Microsoft::DirectX12-Core PROPERTIES IMPORTED_GLOBAL TRUE)
set_target_properties(Microsoft::DirectX12-Layers PROPERTIES IMPORTED_GLOBAL TRUE)
