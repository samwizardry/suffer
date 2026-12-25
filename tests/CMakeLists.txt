file(GLOB_RECURSE test_sources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

if(NOT test_sources)
    message(STATUS "No test sources found; skipping suffer-core-tests")
    return()
endif()

# DELETE ABOSE

find_package(Catch2 3 CONFIG REQUIRED)
include(Catch)

add_executable(suffer-core-tests ${test_sources})

suffer_configure_test(suffer-core-tests
    DEPS
        suffer::core
)
