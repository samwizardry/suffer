find_package(directxmath CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(xxHash CONFIG REQUIRED)

add_library(suffer-core STATIC)

target_sources(suffer-core
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES
            "include/suffer/core/Assert.h"
            "include/suffer/core/CommandLineArgs.h"
            "include/suffer/core/Core.h"
            "include/suffer/core/Hash.h"
            "include/suffer/core/Log.h"
            "include/suffer/core/Profile.h"
            "include/suffer/core/Result.h"
            "include/suffer/core/Serialization.h"
            "include/suffer/core/StringId.h"
            "include/suffer/core/Timer.h"
            "include/suffer/core/Utils.h"
            "include/suffer/core/Uuid.h"
            "include/suffer/core/containers/MpscQueue.h"
            "include/suffer/core/containers/SlotMap.h"
            "include/suffer/core/containers/SmallVector.h"
            "include/suffer/core/containers/SpscQueue.h"
            "include/suffer/core/events/EventBus.h"
            "include/suffer/core/events/Events.h"
            "include/suffer/core/events/EventScope.h"
            "include/suffer/core/math/Math.h"
            "include/suffer/core/math/MathConvert.h"
            "include/suffer/core/math/MathMatrix.h"
            "include/suffer/core/math/MathMisc.h"
            "include/suffer/core/math/MathTypes.h"
            "include/suffer/core/math/MathVector.h"
            "include/suffer/core/memory/LinearAllocator.h"
            "include/suffer/core/memory/PoolAllocator.h"
            "include/suffer/core/threading/JobSystem.h"
            "include/suffer/core/threading/SpinLock.h"
            "include/suffer/core/threading/WorkStealingDeque.h"
            "include/suffer/core/os/OS.h"
    PRIVATE
        "src/CommandLineArgs.cpp"
        "src/threading/JobSystem.cpp"
        "src/Hash.cpp"
        "src/Log.cpp"
        "src/StringId.cpp"
        "src/Uuid.cpp"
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
        xxHash::xxhash
)

target_compile_definitions(suffer-core PUBLIC
    $<$<CONFIG:Debug>:SUFFER_CONFIG_DEBUG=1>
    $<$<CONFIG:RelWithDebInfo>:SUFFER_CONFIG_DEVELOPMENT=1>
    $<$<CONFIG:Release,MinSizeRel>:SUFFER_CONFIG_SHIPPING=1>
)

if(SUFFER_ENABLE_TRACY)
    find_package(Tracy CONFIG REQUIRED)
    target_link_libraries(suffer-core PUBLIC Tracy::TracyClient)
    target_compile_definitions(suffer-core PUBLIC SUFFER_ENABLE_TRACY=1)
    set_target_properties(Tracy::TracyClient PROPERTIES IMPORTED_GLOBAL TRUE)
else()
    target_compile_definitions(suffer-core PUBLIC SUFFER_ENABLE_TRACY=0)
endif()
