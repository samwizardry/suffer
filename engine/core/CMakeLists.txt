find_package(spdlog CONFIG REQUIRED)
find_package(directxmath CONFIG REQUIRED)

add_library(suffer-core STATIC)

target_sources(suffer-core
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/suffer/core/Assert.h"
            "include/suffer/core/Core.h"
            "include/suffer/core/Log.h"
            "include/suffer/core/SlotMap.h"
            "include/suffer/core/Timer.h"
            "include/suffer/core/Utils.h"
            "include/suffer/core/events/EventBus.h"
            "include/suffer/core/events/Events.h"
            "include/suffer/core/events/EventScope.h"
            "include/suffer/core/math/Math.h"
            "include/suffer/core/math/MathConvert.h"
            "include/suffer/core/math/MathMatrix.h"
            "include/suffer/core/math/MathMisc.h"
            "include/suffer/core/math/MathTypes.h"
            "include/suffer/core/math/MathVector.h"
            "include/suffer/core/os/OS.h"
    PRIVATE
        "src/Log.cpp"
)

if(WIN32)
    target_sources(suffer-core PRIVATE "src/os/win32/Win32OS.cpp")
else()
    target_sources(suffer-core PRIVATE "src/os/posix/PosixOS.cpp")
endif()

suffer_configure_module(suffer-core
    ALIAS suffer::core
    PUBLIC_DEPS
        Microsoft::DirectXMath
    PRIVATE_DEPS
        spdlog::spdlog
)

target_compile_definitions(suffer-core PUBLIC
    $<$<CONFIG:Debug>:SUFFER_CONFIG_DEBUG=1>
    $<$<CONFIG:RelWithDebInfo>:SUFFER_CONFIG_DEVELOPMENT=1>
    $<$<CONFIG:Release,MinSizeRel>:SUFFER_CONFIG_SHIPPING=1>
)
