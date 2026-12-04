// declaration
#include "suffer/core/Log.h"

// c++ std
#include <memory>
#include <mutex>
#include <string>
#include <vector>

// core
#include <suffer/core/Core.h>

// third party
#include <spdlog/spdlog.h>
#include <spdlog/sinks/callback_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#if defined(SUFFER_PLATFORM_WINDOWS)
#include <spdlog/sinks/msvc_sink.h>
#endif

namespace suffer::core {

namespace {

std::shared_ptr<spdlog::logger> s_Logger;
std::mutex s_CallbackMutex;
LogCallback s_Callback;

spdlog::level::level_enum ToSpdlogLevel(LogLevel level) noexcept
{
    switch (level)
    {
    case LogLevel::Trace:    return spdlog::level::trace;
    case LogLevel::Debug:    return spdlog::level::debug;
    case LogLevel::Info:     return spdlog::level::info;
    case LogLevel::Warn:     return spdlog::level::warn;
    case LogLevel::Error:    return spdlog::level::err;
    case LogLevel::Critical: return spdlog::level::critical;
    case LogLevel::Off:      return spdlog::level::off;
    }
    return spdlog::level::info;
}

LogLevel FromSpdlogLevel(spdlog::level::level_enum level) noexcept
{
    switch (level)
    {
    case spdlog::level::trace:    return LogLevel::Trace;
    case spdlog::level::debug:    return LogLevel::Debug;
    case spdlog::level::info:     return LogLevel::Info;
    case spdlog::level::warn:     return LogLevel::Warn;
    case spdlog::level::err:      return LogLevel::Error;
    case spdlog::level::critical: return LogLevel::Critical;
    case spdlog::level::off:      return LogLevel::Off;
    default:                      return LogLevel::Info;
    }
}

} // namespace

void Log::Init(const LogConfig& config)
{
    std::vector<spdlog::sink_ptr> sinks;

    if (config.EnableConsole)
    {
        auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        consoleSink->set_pattern("[%H:%M:%S.%e] [%n] [%^%l%$] %v");
        sinks.push_back(std::move(consoleSink));
    }

#if defined(SUFFER_PLATFORM_WINDOWS)
    if (config.EnableMsvcOutput)
    {
        auto msvcSink = std::make_shared<spdlog::sinks::msvc_sink_mt>();
        msvcSink->set_pattern("[%H:%M:%S.%e] [%n] [%l] %v");
        sinks.push_back(std::move(msvcSink));
    }
#endif

    if (!config.LogFilePath.empty())
    {
        constexpr std::size_t maxFileSize = 5 * 1024 * 1024; // 5 MB
        constexpr std::size_t maxFiles = 3;
        auto fileSink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            std::string{ config.LogFilePath }, maxFileSize, maxFiles);
        fileSink->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%n] [%l] %v");
        sinks.push_back(std::move(fileSink));
    }

    auto callbackSink = std::make_shared<spdlog::sinks::callback_sink_mt>(
        [](const spdlog::details::log_msg& msg)
        {
            std::scoped_lock lock{ s_CallbackMutex };
            if (s_Callback)
            {
                s_Callback(
                    FromSpdlogLevel(msg.level),
                    std::string_view{ msg.payload.data(), msg.payload.size() });
            }
        });
    sinks.push_back(std::move(callbackSink));

    s_Logger = std::make_shared<spdlog::logger>(
        std::string{ config.AppName }, sinks.begin(), sinks.end());
    s_Logger->set_level(ToSpdlogLevel(config.MinLevel));
    s_Logger->flush_on(ToSpdlogLevel(config.FlushOnLevel));
}

void Log::Shutdown()
{
    {
        std::scoped_lock lock{ s_CallbackMutex };
        s_Callback = nullptr;
    }
    if (s_Logger)
    {
        s_Logger->flush();
        s_Logger.reset();
    }
    spdlog::shutdown();
}

void Log::SetLevel(LogLevel level)
{
    if (s_Logger)
    {
        s_Logger->set_level(ToSpdlogLevel(level));
    }
}

void Log::SetCallback(LogCallback callback)
{
    std::scoped_lock lock{ s_CallbackMutex };
    s_Callback = std::move(callback);
}

void Log::Write(LogLevel level, std::string_view message)
{
    s_Logger->log(ToSpdlogLevel(level), message);
}

} // namespace suffer::core
