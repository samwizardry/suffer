find_package(fmt CONFIG REQUIRED)

add_library(suffer-core STATIC
    "include/suffer/core/Log.h"
    "src/Log.cpp"
 "include/suffer/core/StdPch.h" "src/pch.h" "include/suffer/core/Core.h")

suffer_configure_module(suffer-core
    ALIAS suffer::core
    PCH "src/pch.h"
    PRIVATE_DEPS
        fmt::fmt
)