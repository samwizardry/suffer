find_package(Catch2 3 CONFIG REQUIRED)
include(Catch)

add_executable(suffer-core-tests)

target_sources(suffer-core-tests
    PRIVATE
        "core/CommandLineArgsTests.cpp"
        "core/CoreTests.cpp"
        "core/EventBusTests.cpp"
        "core/HashTests.cpp"
        "core/JobSystemTests.cpp"
        "core/LinearAllocatorTests.cpp"
        "core/LogTests.cpp"
        "core/MathTests.cpp"
        "core/MpscQueueTests.cpp"
        "core/OSTests.cpp"
        "core/PoolAllocatorTests.cpp"
        "core/ResultTests.cpp"
        "core/SerializationTests.cpp"
        "core/SlotMapTests.cpp"
        "core/SmallVectorTests.cpp"
        "core/SpinLockTests.cpp"
        "core/SpscQueueTests.cpp"
        "core/StringIdTests.cpp"
        "core/TimerTests.cpp"
        "core/UtilsTests.cpp"
        "core/UuidTests.cpp"
        "core/WorkStealingDequeTests.cpp"
        "simulation/SystemsTests.cpp"
        "simulation/WorldTests.cpp"
)

suffer_configure_test(suffer-core-tests
    DEPS
        suffer::core
        suffer::simulation
)

if(SUFFER_BUILD_CLIENT)
    add_executable(suffer-client-tests)

    target_sources(suffer-client-tests
        PRIVATE
            "client/ClientSystemsTests.cpp"
            "client/FixedTimestepTests.cpp"
    )

    suffer_configure_test(suffer-client-tests
        DEPS
            suffer::client
    )
endif()
