find_package(nvrhi CONFIG REQUIRED)

add_library(suffer-rhi STATIC
    "src/pch.h" "src/Constants.h"
    "include/suffer/rhi/RHI.h" "src/RHI.cpp"
)

suffer_configure_module(suffer-rhi
    ALIAS suffer::rhi
    #PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
        suffer::platform
        nvrhi
)
