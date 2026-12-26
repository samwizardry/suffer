cmake_minimum_required(VERSION 4.3)

set(CMAKE_EXPERIMENTAL_CXX_MODULE_CMAKE_API
    "0e5b6991-d74f-4b3d-a41c-cf096e0b2508")

if(CMAKE_VERSION VERSION_LESS "3.31.8")
    set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "0e5b6991-d74f-4b3d-a41c-cf096e0b2508")
elseif(CMAKE_VERSION VERSION_LESS "4.0.0")
    set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")
elseif(CMAKE_VERSION VERSION_LESS "4.0.3")
    set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "a9e1cf81-9932-4810-974b-6eccaf14e457")
elseif(CMAKE_VERSION VERSION_LESS "4.3.0")
    set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")
elseif(CMAKE_VERSION VERSION_LESS "4.4.0")
    set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "451f2fe2-a8a2-47c3-bc32-94786d8fc91b")
elseif(CMAKE_VERSION VERSION_LESS "4.5.0")
    set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "f35a9ac6-8463-4d38-8eec-5d6008153e7d")
endif()

if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    #set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>")
endif()

project(suffer VERSION 0.1.0 LANGUAGES C CXX)

if(MSVC)
    string(APPEND CMAKE_C_FLAGS " /utf-8")
    string(APPEND CMAKE_CXX_FLAGS " /utf-8")
endif()

set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(SufferHelpers)

option(SUFFER_BUILD_TESTS "Build unit tests" ON)
option(SUFFER_BUILD_CLIENT "Build client-only engine modules and runtime" ON)
option(SUFFER_BUILD_EDITOR "Build editor application (Windows only)" OFF)
option(SUFFER_ENABLE_CLANG_TIDY "Run clang-tidy during build" OFF)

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