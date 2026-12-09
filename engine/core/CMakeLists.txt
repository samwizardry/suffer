find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)

add_library(suffer-core STATIC
    "include/suffer/core/Log.h"
    "src/Log.cpp"
 "include/suffer/core/CorePch.h" "src/pch.h" "include/suffer/core/Core.h" "include/suffer/core/SlotMap.h" )

suffer_configure_module(suffer-core
    ALIAS suffer::core
    PCH "src/pch.h"
    PUBLIC_DEPS
        fmt::fmt
    PRIVATE_DEPS
        spdlog::spdlog
)