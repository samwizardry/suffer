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
    Trace = 0,
    Debug = 1,
    Info = 2,
    Warn = 3,
    Error = 4,
    Critical = 5,
    Off = 6
};

struct LogConfig
{
    std::string_view AppName = "suffer";
    std::string_view LogFilePath = {};
    LogLevel MinLevel = LogLevel::Trace;
    LogLevel FlushOnLevel = LogLevel::Error;
    bool EnableConsole = true;
    bool EnableMsvcOutput = false;
};

using LogCallback = std::function<void(LogLevel level, std::string_view message)>;

class Log
{
public:
    static void Init(const LogConfig& config = {});
    static void Shutdown();

    static void SetLevel(LogLevel level);
    static void SetCallback(LogCallback callback);

    static void Write(LogLevel level, std::string_view message);

    template <typename... Args> requires (sizeof...(Args) > 0)
    static void Write(LogLevel level, fmt::format_string<Args...> formatStr, Args&&... args)
    {
        Write(level, fmt::vformat(formatStr.get(), fmt::make_format_args(args...)));
    }
};

} // namespace suffer::core

#define SUFFER_LOG_LEVEL_TRACE    0
#define SUFFER_LOG_LEVEL_DEBUG    1
#define SUFFER_LOG_LEVEL_INFO     2
#define SUFFER_LOG_LEVEL_WARN     3
#define SUFFER_LOG_LEVEL_ERROR    4
#define SUFFER_LOG_LEVEL_CRITICAL 5
#define SUFFER_LOG_LEVEL_OFF      6

#ifndef SUFFER_LOG_ACTIVE_LEVEL
#ifdef NDEBUG
#define SUFFER_LOG_ACTIVE_LEVEL SUFFER_LOG_LEVEL_INFO
#else
#define SUFFER_LOG_ACTIVE_LEVEL SUFFER_LOG_LEVEL_TRACE
#endif
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_TRACE
#define SUFFER_LOG_TRACE(...)    ::suffer::core::Log::Write(::suffer::core::LogLevel::Trace, __VA_ARGS__)
#else
#define SUFFER_LOG_TRACE(...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_DEBUG
#define SUFFER_LOG_DEBUG(...)    ::suffer::core::Log::Write(::suffer::core::LogLevel::Debug, __VA_ARGS__)
#else
#define SUFFER_LOG_DEBUG(...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_INFO
#define SUFFER_LOG_INFO(...)     ::suffer::core::Log::Write(::suffer::core::LogLevel::Info, __VA_ARGS__)
#else
#define SUFFER_LOG_INFO(...)     ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_WARN
#define SUFFER_LOG_WARN(...)     ::suffer::core::Log::Write(::suffer::core::LogLevel::Warn, __VA_ARGS__)
#else
#define SUFFER_LOG_WARN(...)     ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_ERROR
#define SUFFER_LOG_ERROR(...)    ::suffer::core::Log::Write(::suffer::core::LogLevel::Error, __VA_ARGS__)
#else
#define SUFFER_LOG_ERROR(...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_CRITICAL
#define SUFFER_LOG_CRITICAL(...) ::suffer::core::Log::Write(::suffer::core::LogLevel::Critical, __VA_ARGS__)
#else
#define SUFFER_LOG_CRITICAL(...) ((void)0)
#endif
