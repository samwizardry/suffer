add_library(suffer-client STATIC)

target_sources(suffer-client
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/suffer/client/ClientContext.h"
            "include/suffer/client/ClientHost.h"
            "include/suffer/client/Components.h"
            "include/suffer/client/FixedTimestep.h"
            "include/suffer/client/IApplication.h"
            "include/suffer/client/RenderTime.h"
            "include/suffer/client/Systems.h"
    PRIVATE
        "src/ClientHost.cpp"
        "src/Constants.h"
        "src/Systems.cpp"
)

suffer_configure_module(suffer-client
    ALIAS suffer::client
    PUBLIC_DEPS
        suffer::core
        suffer::simulation
        suffer::platform
        suffer::rhi
        suffer::renderer
)
