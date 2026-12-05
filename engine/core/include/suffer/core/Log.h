#pragma once

// c++ std
#include <cstdint>
#include <functional>
#include <string_view>

// third party
#include <fmt/format.h>

namespace suffer::core {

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
    std::string_view Name;
    LogLevel DefaultLevel = LogLevel::Verbose;
};

inline constexpr LogCategory CoreLogCategory{ .Name = "Core" };

struct LogConfig
{
    std::string_view AppName = "suffer";
    std::string_view LogFilePath;
    LogLevel MinLevel = LogLevel::Verbose;
    LogLevel FlushOnLevel = LogLevel::Error;
    bool EnableConsole = true;
    bool EnableMsvcOutput = false;
};

using LogCallback = std::function<void(std::string_view category, LogLevel level, std::string_view message)>;

class Log
{
public:
    static void Init(const LogConfig& config = {});
    static void Shutdown();

    static void SetGlobalLevel(LogLevel level);
    static void SetCategoryLevel(const LogCategory& category, LogLevel level);
    static void SetCategoryLevel(std::string_view categoryName, LogLevel level);
    static void SetCallback(LogCallback callback);

    static void Write(const LogCategory& category, LogLevel level, std::string_view message);

    template <typename... Args> requires (sizeof...(Args) > 0)
    static void Write(const LogCategory& category, LogLevel level, fmt::format_string<Args...> formatStr, const Args&... args)
    {
        Write(category, level, fmt::vformat(formatStr.get(), fmt::make_format_args(args...)));
    }
};

}

// NOLINTBEGIN(cppcoreguidelines-macro-usage)

#define SUFFER_LOG_LEVEL_VERBOSE  0
#define SUFFER_LOG_LEVEL_DEBUG    1
#define SUFFER_LOG_LEVEL_INFO     2
#define SUFFER_LOG_LEVEL_WARN     3
#define SUFFER_LOG_LEVEL_ERROR    4
#define SUFFER_LOG_LEVEL_FATAL    5
#define SUFFER_LOG_LEVEL_OFF      6

#ifndef SUFFER_LOG_ACTIVE_LEVEL
#ifdef NDEBUG
#define SUFFER_LOG_ACTIVE_LEVEL SUFFER_LOG_LEVEL_INFO
#else
#define SUFFER_LOG_ACTIVE_LEVEL SUFFER_LOG_LEVEL_VERBOSE
#endif
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_VERBOSE
#define SUFFER_LOG_VERBOSE(category, ...)    ::suffer::core::Log::Write(category, ::suffer::core::LogLevel::Verbose, __VA_ARGS__)
#else
#define SUFFER_LOG_VERBOSE(category, ...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_DEBUG
#define SUFFER_LOG_DEBUG(category, ...)    ::suffer::core::Log::Write(category, ::suffer::core::LogLevel::Debug, __VA_ARGS__)
#else
#define SUFFER_LOG_DEBUG(category, ...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_INFO
#define SUFFER_LOG_INFO(category, ...)     ::suffer::core::Log::Write(category, ::suffer::core::LogLevel::Info, __VA_ARGS__)
#else
#define SUFFER_LOG_INFO(category, ...)     ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_WARN
#define SUFFER_LOG_WARN(category, ...)     ::suffer::core::Log::Write(category, ::suffer::core::LogLevel::Warn, __VA_ARGS__)
#else
#define SUFFER_LOG_WARN(category, ...)     ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_ERROR
#define SUFFER_LOG_ERROR(category, ...)    ::suffer::core::Log::Write(category, ::suffer::core::LogLevel::Error, __VA_ARGS__)
#else
#define SUFFER_LOG_ERROR(category, ...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_FATAL
#define SUFFER_LOG_FATAL(category, ...) ::suffer::core::Log::Write(category, ::suffer::core::LogLevel::Fatal, __VA_ARGS__)
#else
#define SUFFER_LOG_FATAL(category, ...) ((void)0)
#endif

// NOLINTEND(cppcoreguidelines-macro-usage)
