find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(directxmath CONFIG REQUIRED)

add_library(suffer-core STATIC
    "include/suffer/core/CorePch.h"
    "src/pch.h"
    "include/suffer/core/Core.h"
    "include/suffer/core/Assert.h"
    "include/suffer/core/Log.h"
    "src/Log.cpp"
    "include/suffer/core/SlotMap.h"
    "include/suffer/core/Math.h"
    "include/suffer/core/MathMatrix.h"
    "include/suffer/core/MathVector.h"
    "include/suffer/core/MathConvert.h"
    "include/suffer/core/EventBus.h"
    "include/suffer/core/EventScope.h"
    "include/suffer/core/Events.h"
    "include/suffer/core/Utils.h"
    "include/suffer/core/Timer.h"
)

suffer_configure_module(suffer-core
    ALIAS suffer::core
    #PCH "src/pch.h"
    PUBLIC_DEPS
        fmt::fmt
        Microsoft::DirectXMath
    PRIVATE_DEPS
        spdlog::spdlog
)

target_compile_definitions(suffer-core PUBLIC
    $<$<CONFIG:Debug>:SUFFER_CONFIG_DEBUG=1>
    $<$<CONFIG:RelWithDebInfo>:SUFFER_CONFIG_DEVELOPMENT=1>
    $<$<CONFIG:Release,MinSizeRel>:SUFFER_CONFIG_SHIPPING=1>
)
