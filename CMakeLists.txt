cmake_minimum_required(VERSION 3.28)

if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>")
endif()

project(suffer VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(SufferHelpers)

option(SUFFER_ENABLE_CLANG_TIDY "Run clang-tidy during build" OFF)

if(SUFFER_ENABLE_CLANG_TIDY)
    find_program(SUFFER_CLANG_TIDY_EXE NAMES clang-tidy)
    if(NOT SUFFER_CLANG_TIDY_EXE)
        message(FATAL_ERROR "SUFFER_ENABLE_CLANG_TIDY=ON, but clang-tidy was not found in PATH")
    endif()
    message(STATUS "Clang-Tidy enabled: ${SUFFER_CLANG_TIDY_EXE}")
endif()

option(SUFFER_BUILD_TESTS "Build unit tests" ON)
option(SUFFER_BUILD_CLIENT "Build client-only engine modules and runtime" ON)
option(SUFFER_BUILD_EDITOR "Build editor application (Windows only)" OFF)

if(SUFFER_BUILD_EDITOR AND NOT WIN32)
    message(FATAL_ERROR "SUFFER_BUILD_EDITOR=ON is only supported on Windows")
endif()

if(SUFFER_BUILD_EDITOR AND NOT SUFFER_BUILD_CLIENT)
    message(FATAL_ERROR "SUFFER_BUILD_EDITOR=ON requires SUFFER_BUILD_CLIENT=ON")
endif()

set(SUFFER_GAME "bomberman" CACHE STRING "Active game target built into runtime")
set_property(CACHE SUFFER_GAME PROPERTY STRINGS "bomberman")

add_subdirectory("engine/core")
add_subdirectory("engine/simulation")
#add_subdirectory("apps/server")

if(SUFFER_BUILD_CLIENT)
    option(SUFFER_WITH_D3D12 "Build D3D12 RHI backend" ${WIN32})

    if(SUFFER_WITH_D3D12 AND NOT WIN32)
        message(FATAL_ERROR "SUFFER_WITH_D3D12=ON is only supported on Windows")
    endif()

    add_subdirectory("engine/platform")
    add_subdirectory("engine/rhi")

    if(SUFFER_WITH_D3D12)
        add_subdirectory("engine/rhi-d3d12")
    endif()

    add_subdirectory("engine/renderer")
    add_subdirectory("engine/client")

    if(SUFFER_GAME STREQUAL "bomberman")
        add_subdirectory("games/bomberman")
        set(SUFFER_ACTIVE_GAME_TARGET games::bomberman)
        set(SUFFER_ACTIVE_GAME_DEFINE SUFFER_GAME_BOMBERMAN=1)
    else()
        message(FATAL_ERROR "Unknown SUFFER_GAME='${SUFFER_GAME}'")
    endif()

    add_subdirectory("apps/runtime")

    #if(SUFFER_BUILD_EDITOR)
    #    add_subdirectory("apps/editor")
    #endif()
endif()

if(SUFFER_BUILD_TESTS)
    enable_testing()
    add_subdirectory("tests")
endif()
