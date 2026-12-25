module;

#include <fmt/format.h>

export module suffer.core.assert;

import std;

export import suffer.core.log;

export namespace suffer::core::detail {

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
