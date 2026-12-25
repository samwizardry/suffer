#pragma once

// NOLINTBEGIN(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum)

#ifdef SUFFER_CONFIG_DEBUG
#define SUFFER_ENABLE_ASSERTS 1
#define SUFFER_ENABLE_GPU_VALIDATION 1
#define SUFFER_ENABLE_SHADER_DEBUG 1
#define SUFFER_ENABLE_DEV_TOOLS 1
#elif defined(SUFFER_CONFIG_DEVELOPMENT)
#define SUFFER_ENABLE_ASSERTS 1
#define SUFFER_ENABLE_GPU_VALIDATION 0
#define SUFFER_ENABLE_SHADER_DEBUG 0
#define SUFFER_ENABLE_DEV_TOOLS 1
#elif defined(SUFFER_CONFIG_SHIPPING)
#define SUFFER_ENABLE_ASSERTS 0
#define SUFFER_ENABLE_GPU_VALIDATION 0
#define SUFFER_ENABLE_SHADER_DEBUG 0
#define SUFFER_ENABLE_DEV_TOOLS 0
#else
#error "Unknown build configuration!"
#endif


#ifdef _WIN32
#define SUFFER_PLATFORM_WINDOWS 1
#elif defined(__linux__)
#define SUFFER_PLATFORM_LINUX 1
#elif defined(__APPLE__)
#define SUFFER_PLATFORM_MACOS 1
#else
#error "Unsupported platform!"
#endif


#ifdef SUFFER_PLATFORM_LINUX
#include <csignal>
#endif


#ifdef _MSC_VER
#define SUFFER_DEBUGBREAK() __debugbreak()
#define SUFFER_COMPILER_UNREACHABLE() __assume(false)
#elif defined(__clang__)
#define SUFFER_DEBUGBREAK() __builtin_debugtrap()
#define SUFFER_COMPILER_UNREACHABLE() __builtin_unreachable()
#elif defined(__GNUC__)
#define SUFFER_DEBUGBREAK() ::std::raise(SIGTRAP)
#define SUFFER_COMPILER_UNREACHABLE() __builtin_unreachable()
#else
#error "Unsupported compiler!"
#endif

// NOLINTEND(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum)
