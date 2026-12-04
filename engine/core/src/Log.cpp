// declaration
#include "suffer/core/Log.h"

// c++ std
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

// core
#include <suffer/core/Core.h>

// third party
#include <spdlog/spdlog.h>
#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/callback_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#if defined(SUFFER_PLATFORM_WINDOWS)
#include <spdlog/sinks/msvc_sink.h>
#endif

namespace suffer::core {

namespace {

std::mutex s_StateMutex;
bool s_Initialized = false;
LogLevel s_GlobalMinLevel = LogLevel::Verbose;
LogLevel s_FlushOnLevel = LogLevel::Error;
std::vector<spdlog::sink_ptr> s_Sinks;
std::map<std::string, std::shared_ptr<spdlog::logger>, std::less<>> s_Loggers;
std::map<std::string, LogLevel, std::less<>> s_CategoryOverrides;

std::mutex s_CallbackMutex;
LogCallback s_Callback;

spdlog::level::level_enum ToSpdlogLevel(LogLevel level) noexcept
{
    switch (level)
    {
    case LogLevel::Verbose: return spdlog::level::trace;
    case LogLevel::Debug:   return spdlog::level::debug;
    case LogLevel::Info:    return spdlog::level::info;
    case LogLevel::Warn:    return spdlog::level::warn;
    case LogLevel::Error:   return spdlog::level::err;
    case LogLevel::Fatal:   return spdlog::level::critical;
    case LogLevel::Off:     return spdlog::level::off;
    }
    return spdlog::level::info;
}

LogLevel FromSpdlogLevel(spdlog::level::level_enum level) noexcept
{
    switch (level)
    {
    case spdlog::level::trace:    return LogLevel::Verbose;
    case spdlog::level::debug:    return LogLevel::Debug;
    case spdlog::level::info:     return LogLevel::Info;
    case spdlog::level::warn:     return LogLevel::Warn;
    case spdlog::level::err:      return LogLevel::Error;
    case spdlog::level::critical: return LogLevel::Fatal;
    case spdlog::level::off:      return LogLevel::Off;
    default:                      return LogLevel::Info;
    }
}

class LevelNameFormatter final : public spdlog::custom_flag_formatter
{
public:
    explicit LevelNameFormatter(bool isShort = false) noexcept
        : m_Short{ isShort }
    {
    }

    void format(const spdlog::details::log_msg& msg, const std::tm&, spdlog::memory_buf_t& dest) override
    {
        std::string_view name = m_Short ? "INF" : "INFO";
        switch (msg.level)
        {
        case spdlog::level::trace:    name = m_Short ? "VRB" : "VERBOSE"; break;
        case spdlog::level::debug:    name = m_Short ? "DBG" : "DEBUG";   break;
        case spdlog::level::info:     name = m_Short ? "INF" : "INFO";    break;
        case spdlog::level::warn:     name = m_Short ? "WRN" : "WARNING"; break;
        case spdlog::level::err:      name = m_Short ? "ERR" : "ERROR";   break;
        case spdlog::level::critical: name = m_Short ? "FTL" : "FATAL";   break;
        case spdlog::level::off:      name = "OFF";                       break;
        default: break;
        }
        dest.append(name.data(), name.data() + name.size());
    }

    std::unique_ptr<custom_flag_formatter> clone() const override
    {
        return std::make_unique<LevelNameFormatter>(m_Short);
    }

private:
    bool m_Short = false;
};

std::unique_ptr<spdlog::formatter> MakeFormatter(std::string pattern)
{
    auto formatter = std::make_unique<spdlog::pattern_formatter>();
    formatter->add_flag<LevelNameFormatter>('*', false);
    formatter->add_flag<LevelNameFormatter>('k', true);
    formatter->set_pattern(std::move(pattern));
    return formatter;
}

void InitUnlocked(const LogConfig& config)
{
    s_Sinks.clear();
    s_Loggers.clear();
    s_GlobalMinLevel = config.MinLevel;
    s_FlushOnLevel = config.FlushOnLevel;

    if (config.EnableConsole)
    {
        auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        consoleSink->set_formatter(MakeFormatter("[%H:%M:%S.%e] [%n] [%^%*%$] %v"));
        s_Sinks.push_back(std::move(consoleSink));
    }

#if defined(SUFFER_PLATFORM_WINDOWS)
    if (config.EnableMsvcOutput)
    {
        auto msvcSink = std::make_shared<spdlog::sinks::msvc_sink_mt>();
        msvcSink->set_formatter(MakeFormatter("[%H:%M:%S.%e] [%n] [%*] %v"));
        s_Sinks.push_back(std::move(msvcSink));
    }
#endif

    if (!config.LogFilePath.empty())
    {
        constexpr std::size_t maxFileSize = 5 * 1024 * 1024; // 5 MB
        constexpr std::size_t maxFiles = 3;
        auto fileSink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            std::string{ config.LogFilePath }, maxFileSize, maxFiles);
        fileSink->set_formatter(MakeFormatter("[%Y-%m-%d %H:%M:%S.%e] [%n] [%*] %v"));
        s_Sinks.push_back(std::move(fileSink));
    }

    auto callbackSink = std::make_shared<spdlog::sinks::callback_sink_mt>(
        [](const spdlog::details::log_msg& msg)
        {
            std::scoped_lock lock{ s_CallbackMutex };
            if (s_Callback)
            {
                s_Callback(
                    std::string_view{ msg.logger_name.data(), msg.logger_name.size() },
                    FromSpdlogLevel(msg.level),
                    std::string_view{ msg.payload.data(), msg.payload.size() });
            }
        });
    s_Sinks.push_back(std::move(callbackSink));

    s_Initialized = true;
}

std::shared_ptr<spdlog::logger> GetOrCreateLogger(const LogCategory& category)
{
    std::scoped_lock lock{ s_StateMutex };

    if (!s_Initialized)
    {
        InitUnlocked(LogConfig{});
    }

    if (auto it = s_Loggers.find(category.Name); it != s_Loggers.end())
    {
        return it->second;
    }

    auto logger = std::make_shared<spdlog::logger>(
        std::string{ category.Name }, s_Sinks.begin(), s_Sinks.end());

    LogLevel effectiveLevel = std::max(s_GlobalMinLevel, category.DefaultLevel);
    if (auto overrideIt = s_CategoryOverrides.find(category.Name); overrideIt != s_CategoryOverrides.end())
    {
        effectiveLevel = overrideIt->second;
    }

    logger->set_level(ToSpdlogLevel(effectiveLevel));
    logger->flush_on(ToSpdlogLevel(s_FlushOnLevel));

    s_Loggers.emplace(std::string{ category.Name }, logger);
    return logger;
}

} // namespace

void Log::Init(const LogConfig& config)
{
    std::scoped_lock lock{ s_StateMutex };
    InitUnlocked(config);
}

void Log::Shutdown()
{
    {
        std::scoped_lock lock{ s_CallbackMutex };
        s_Callback = nullptr;
    }

    {
        std::scoped_lock lock{ s_StateMutex };
        for (auto& [name, logger] : s_Loggers)
        {
            logger->flush();
        }
        s_Loggers.clear();
        s_CategoryOverrides.clear();
        s_Sinks.clear();
        s_Initialized = false;
    }

    spdlog::shutdown();
}

void Log::SetGlobalLevel(LogLevel level)
{
    std::scoped_lock lock{ s_StateMutex };
    s_GlobalMinLevel = level;
    for (auto& [name, logger] : s_Loggers)
    {
        if (!s_CategoryOverrides.contains(name))
        {
            logger->set_level(ToSpdlogLevel(level));
        }
    }
}

void Log::SetCategoryLevel(const LogCategory& category, LogLevel level)
{
    SetCategoryLevel(category.Name, level);
}

void Log::SetCategoryLevel(std::string_view categoryName, LogLevel level)
{
    std::scoped_lock lock{ s_StateMutex };
    s_CategoryOverrides[std::string{ categoryName }] = level;

    if (auto it = s_Loggers.find(categoryName); it != s_Loggers.end())
    {
        it->second->set_level(ToSpdlogLevel(level));
    }
}

void Log::SetCallback(LogCallback callback)
{
    std::scoped_lock lock{ s_CallbackMutex };
    s_Callback = std::move(callback);
}

void Log::Write(const LogCategory& category, LogLevel level, std::string_view message)
{
    auto logger = GetOrCreateLogger(category);
    logger->log(ToSpdlogLevel(level), message);
}

} // namespace suffer::core
