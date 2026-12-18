find_package(Catch2 3 CONFIG REQUIRED)
include(Catch)

add_executable(suffer-core-tests
    "core/SlotMapTests.cpp"
)

suffer_configure_test(suffer-core-tests
    DEPS
        suffer::core
)
