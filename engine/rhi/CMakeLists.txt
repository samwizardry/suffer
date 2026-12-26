find_package(nvrhi CONFIG REQUIRED)

add_library(suffer-rhi STATIC)

target_sources(suffer-rhi
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/suffer/rhi/RHI.h"
    PRIVATE
        "src/Constants.h"
        "src/RHI.cpp"
)

suffer_configure_module(suffer-rhi
    ALIAS suffer::rhi
    PUBLIC_DEPS
        suffer::core
        suffer::platform
        nvrhi
)
