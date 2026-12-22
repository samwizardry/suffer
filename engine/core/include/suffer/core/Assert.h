#pragma once

// core
#include "Core.h"

// deps
#include <suffer/core/Log.h>

namespace suffer::core::detail {

struct AssertReporter
{
    const char* kind;
    const char* expr;
    const char* file;
    int line;

    void operator()() const
    {
        Log::write(CoreLogCategory, LogLevel::Fatal,
            "{} failed: ({}) at {}:{}", kind, expr, file, line);
    }

    template <typename... Args>
    void operator()(fmt::format_string<Args...> formatStr, const Args&... args) const
    {
        Log::write(CoreLogCategory, LogLevel::Fatal,
            "{} failed: ({}) at {}:{} | {}",
            kind, expr, file, line, fmt::vformat(formatStr.get(), fmt::make_format_args(args...)));
    }
};

}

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
