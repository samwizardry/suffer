find_package(nvrhi CONFIG REQUIRED)

add_library(suffer-rhi STATIC)

target_sources(suffer-rhi
    PUBLIC
        FILE_SET public_rhi_modules
        TYPE CXX_MODULES
        BASE_DIRS include
        FILES
            "include/suffer/rhi/RHI.cppm"
    PRIVATE
        FILE_SET private_rhi_modules
        TYPE CXX_MODULES
        BASE_DIRS src
        FILES
            "src/Constants.cppm"
    PRIVATE
        "src/RHI.cpp"
)

suffer_configure_module(suffer-rhi
    ALIAS suffer::rhi
    PUBLIC_DEPS
        suffer::core
        suffer::platform
        nvrhi
)

set_property(TARGET suffer-core PROPERTY CXX_MODULE_STD ON)
