add_library(suffer-client STATIC
    "src/pch.h"
    "src/Constants.h"
    "include/suffer/client/ClientHost.h"
    "src/ClientHost.cpp"
)

suffer_configure_module(suffer-client
    ALIAS suffer::client
    PCH "src/pch.h"
    PUBLIC_DEPS
        suffer::core
        suffer::simulation
        suffer::platform
        suffer::rhi
        suffer::renderer
)
