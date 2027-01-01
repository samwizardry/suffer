#pragma once

// std
#include <cstdint>
#include <format>
#include <functional>
#include <string>
#include <string_view>
#include <utility>

// deps
#include <suffer/core/Core.h>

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
    static void write(const LogCategory& category, LogLevel level, std::format_string<Args...> formatStr, Args&&... args)
    {
        write(category, level, std::format(formatStr, std::forward<Args>(args)...));
    }
};

struct LogGuard
{
    explicit LogGuard(const LogConfig& config = {})
    {
        Log::init(config);
    }

    ~LogGuard()
    {
        Log::shutdown();
    }

    LogGuard(const LogGuard&) = delete;
    LogGuard& operator=(const LogGuard&) = delete;
    LogGuard(LogGuard&&) = delete;
    LogGuard& operator=(LogGuard&&) = delete;
};

}

#define SUFFER_LOG_LEVEL_VERBOSE  0
#define SUFFER_LOG_LEVEL_DEBUG    1
#define SUFFER_LOG_LEVEL_INFO     2
#define SUFFER_LOG_LEVEL_WARN     3
#define SUFFER_LOG_LEVEL_ERROR    4
#define SUFFER_LOG_LEVEL_FATAL    5
#define SUFFER_LOG_LEVEL_OFF      6

#ifndef SUFFER_LOG_ACTIVE_LEVEL
#ifdef SUFFER_CONFIG_DEBUG
#define SUFFER_LOG_ACTIVE_LEVEL SUFFER_LOG_LEVEL_VERBOSE
#elifdef SUFFER_CONFIG_DEVELOPMENT
#define SUFFER_LOG_ACTIVE_LEVEL SUFFER_LOG_LEVEL_INFO
#elifdef SUFFER_CONFIG_SHIPPING
#define SUFFER_LOG_ACTIVE_LEVEL SUFFER_LOG_LEVEL_INFO
#else
#error "Unknown build configuration!"
#endif
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_VERBOSE
#define SUFFER_LOG_VERBOSE(category, ...)    ::suffer::core::Log::write(category, ::suffer::core::LogLevel::Verbose, __VA_ARGS__)
#else
#define SUFFER_LOG_VERBOSE(category, ...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_DEBUG
#define SUFFER_LOG_DEBUG(category, ...)    ::suffer::core::Log::write(category, ::suffer::core::LogLevel::Debug, __VA_ARGS__)
#else
#define SUFFER_LOG_DEBUG(category, ...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_INFO
#define SUFFER_LOG_INFO(category, ...)     ::suffer::core::Log::write(category, ::suffer::core::LogLevel::Info, __VA_ARGS__)
#else
#define SUFFER_LOG_INFO(category, ...)     ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_WARN
#define SUFFER_LOG_WARN(category, ...)     ::suffer::core::Log::write(category, ::suffer::core::LogLevel::Warn, __VA_ARGS__)
#else
#define SUFFER_LOG_WARN(category, ...)     ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_ERROR
#define SUFFER_LOG_ERROR(category, ...)    ::suffer::core::Log::write(category, ::suffer::core::LogLevel::Error, __VA_ARGS__)
#else
#define SUFFER_LOG_ERROR(category, ...)    ((void)0)
#endif

#if SUFFER_LOG_ACTIVE_LEVEL <= SUFFER_LOG_LEVEL_FATAL
#define SUFFER_LOG_FATAL(category, ...) ::suffer::core::Log::write(category, ::suffer::core::LogLevel::Fatal, __VA_ARGS__)
#else
#define SUFFER_LOG_FATAL(category, ...) ((void)0)
#endif
