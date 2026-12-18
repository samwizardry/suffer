cmake_minimum_required(VERSION 3.28)

if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    #set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>")
endif()

project(suffer VERSION 0.1.0 LANGUAGES C CXX)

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
    add_subdirectory("engine/renderer")

    if(SUFFER_WITH_D3D12)
        add_subdirectory("engine/rhi-d3d12")
    endif()

    #dd_subdirectory("engine/client")
    #add_subdirectory("apps/runtime")

    add_subdirectory("apps/ez")

    #if(SUFFER_BUILD_EDITOR)
    #    add_subdirectory("apps/editor")
    #endif()
endif()

if(SUFFER_BUILD_TESTS)
    enable_testing()
    add_subdirectory("tests")
endif()