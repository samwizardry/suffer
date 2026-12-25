module;

#include <fmt/format.h>

export module suffer.core.log;

import std;

export namespace suffer::core {

enum class LogLevel : std::uint8_t
{
    Verbose = 0,
    Debug = 1,
    Info = 2,
    Warn = 3,
    Error = 4,
    Fatal = 5,
    Off = 6
};

struct LogCategory
{
    std::string_view name;
    LogLevel defaultLevel = LogLevel::Verbose;
};

inline constexpr LogCategory CoreLogCategory{ .name = "Core" };

struct LogConfig
{
    std::string_view appName = "suffer";
    std::string_view logFilePath;
    LogLevel minLevel = LogLevel::Verbose;
    LogLevel flushOnLevel = LogLevel::Error;
    bool enableConsole = true;
    bool enableMsvcOutput = false;
};

using LogCallback = std::function<void(std::string_view category, LogLevel level, std::string_view message)>;

class Log
{
public:
    static void init(const LogConfig& config = {});
    static void shutdown();

    static void setGlobalLevel(LogLevel level);
    static void setCategoryLevel(const LogCategory& category, LogLevel level);
    static void setCategoryLevel(std::string_view categoryName, LogLevel level);
    static void setCallback(LogCallback callback);

    static void write(const LogCategory& category, LogLevel level, std::string_view message);

    template <typename... Args> requires (sizeof...(Args) > 0)
        static void write(const LogCategory& category, LogLevel level, fmt::format_string<Args...> formatStr, const Args&... args)
    {
        write(category, level, fmt::vformat(formatStr.get(), fmt::make_format_args(args...)));
    }
};

}
