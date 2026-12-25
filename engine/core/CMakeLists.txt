find_package(fmt CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(directxmath CONFIG REQUIRED)

add_library(suffer-core STATIC)

target_sources(suffer-core
    PUBLIC
        "include/suffer/core/CoreMacros.h"
        "include/suffer/core/LogMacros.h"
        "include/suffer/core/AssertMacros.h"
    PUBLIC
        FILE_SET public_core_modules
        TYPE CXX_MODULES
        BASE_DIRS include
        FILES
            "include/suffer/core/Assert.cppm"
            "include/suffer/core/Core.cppm"
            "include/suffer/core/EventBus.cppm"
            "include/suffer/core/Events.cppm"
            "include/suffer/core/EventScope.cppm"
            "include/suffer/core/Log.cppm"
            "include/suffer/core/Math.cppm"
            "include/suffer/core/MathConvert.cppm"
            "include/suffer/core/MathMatrix.cppm"
            "include/suffer/core/MathVector.cppm"
            "include/suffer/core/SlotMap.cppm"
            "include/suffer/core/Timer.cppm"
            "include/suffer/core/Utils.cppm"
    PRIVATE
        "src/Log.cpp"
)

suffer_configure_module(suffer-core
    ALIAS suffer::core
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

set_property(TARGET suffer-core PROPERTY CXX_MODULE_STD ON)
