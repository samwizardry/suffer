find_package(spdlog CONFIG REQUIRED)
find_package(directxmath CONFIG REQUIRED)

add_library(suffer-core STATIC)

target_sources(suffer-core
    PUBLIC
        "include/suffer/core/CoreMacros.h"
        "include/suffer/core/LogMacros.h"
        "include/suffer/core/AssertMacros.h"
        "include/suffer/core/math/MathMacros.h"
    PUBLIC
        FILE_SET public_core_modules
        TYPE CXX_MODULES
        BASE_DIRS include
        FILES
            "include/suffer/core/Assert.cppm"
            "include/suffer/core/Core.cppm"
            "include/suffer/core/EventBus.cppm"
            "include/suffer/core/Events.cppm"
            "include/suffer/core/Log.cppm"
            "include/suffer/core/math/Math.cppm"
            "include/suffer/core/math/MathConvert.cppm"
            "include/suffer/core/math/MathMatrix.cppm"
            "include/suffer/core/math/MathMisc.cppm"
            "include/suffer/core/math/MathTypes.cppm"
            "include/suffer/core/math/MathVector.cppm"
            "include/suffer/core/SlotMap.cppm"
            "include/suffer/core/Timer.cppm"
            "include/suffer/core/Utils.cppm"
    PRIVATE
        "src/Log.cpp")

suffer_configure_module(suffer-core
    ALIAS suffer::core
    PRIVATE_DEPS
        Microsoft::DirectXMath
        spdlog::spdlog
)

target_compile_definitions(suffer-core PUBLIC
    $<$<CONFIG:Debug>:SUFFER_CONFIG_DEBUG=1>
    $<$<CONFIG:RelWithDebInfo>:SUFFER_CONFIG_DEVELOPMENT=1>
    $<$<CONFIG:Release,MinSizeRel>:SUFFER_CONFIG_SHIPPING=1>
)
