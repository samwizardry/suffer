#pragma once

#include "suffer/core/CoreMacros.h"

// NOLINTBEGIN(cppcoreguidelines-macro-usage)

#if SUFFER_ENABLE_ASSERTS

#define SUFFER_ASSERT(condition, ...)                                                                           \
    do                                                                                                          \
    {                                                                                                           \
        if (!(condition)) [[unlikely]]                                                                          \
        {                                                                                                       \
            ::suffer::core::detail::AssertReporter{ "Assertion", #condition, __FILE__, __LINE__ }(__VA_ARGS__); \
            SUFFER_DEBUGBREAK();                                                                                \
        }                                                                                                       \
    } while (false)

#define SUFFER_VERIFY(condition, ...)                                                                           \
    do                                                                                                          \
    {                                                                                                           \
        if (!(condition)) [[unlikely]]                                                                          \
        {                                                                                                       \
            ::suffer::core::detail::AssertReporter{ "Verify", #condition, __FILE__, __LINE__ }(__VA_ARGS__);    \
            SUFFER_DEBUGBREAK();                                                                                \
        }                                                                                                       \
    } while (false)

#define SUFFER_UNREACHABLE(...)                                                                                 \
    do                                                                                                          \
    {                                                                                                           \
        ::suffer::core::detail::AssertReporter{ "Unreachable", "false", __FILE__, __LINE__ }(__VA_ARGS__);      \
        SUFFER_DEBUGBREAK();                                                                                    \
        SUFFER_COMPILER_UNREACHABLE();                                                                          \
    } while (false)

#else

#define SUFFER_ASSERT(condition, ...)        \
    do                                       \
    {                                        \
        (void)sizeof(!(condition));          \
    } while (false)

#define SUFFER_VERIFY(condition, ...)        \
    do                                       \
    {                                        \
        (void)(condition);                   \
    } while (false)

#define SUFFER_UNREACHABLE(...) SUFFER_COMPILER_UNREACHABLE()

#endif

// NOLINTEND(cppcoreguidelines-macro-usage)
