find_package(Catch2 3 CONFIG REQUIRED)
include(Catch)

add_executable(suffer-core-tests)

target_sources(suffer-core-tests
    PRIVATE
        "core/SlotMapTests.cpp"
)

suffer_configure_test(suffer-core-tests
    DEPS
        suffer::core
)
