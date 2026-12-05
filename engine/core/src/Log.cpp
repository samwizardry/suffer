// decl
#include "suffer/core/Log.h"

// std
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <algorithm>
#include <cstddef>
#include <utility>
#include <functional>
#include <ctime>

// core
#include "suffer/core/Core.h"

// deps
#include <spdlog/spdlog.h>
#include <spdlog/pattern_formatter.h>
#include <spdlog/sinks/callback_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#ifdef SUFFER_PLATFORM_WINDOWS
#include <spdlog/sinks/msvc_sink.h>
#endif

namespace suffer::core {

namespace {

struct LogState
{
    std::mutex StateMutex;
    bool Initialized = false;
    LogLevel GlobalMinLevel = LogLevel::Verbose;
    LogLevel FlushOnLevel = LogLevel::Error;
    std::vector<spdlog::sink_ptr> Sinks;
    std::map<std::string, std::shared_ptr<spdlog::logger>, std::less<>> Loggers;
    std::map<std::string, LogLevel, std::less<>> CategoryOverrides;

    std::mutex CallbackMutex;
    LogCallback Callback;
};

LogState& GetState()
{
    static LogState state;
    return state;
}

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

    void format(const spdlog::details::log_msg& msg, [[maybe_unused]] const std::tm& tm, spdlog::memory_buf_t& dest) override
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
        dest.append(std::to_address(name.begin()), std::to_address(name.end()));
    }


    [[nodiscard]] std::unique_ptr<custom_flag_formatter> clone() const override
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
    auto& state = GetState();
    state.Sinks.clear();
    state.Loggers.clear();
    state.GlobalMinLevel = config.MinLevel;
    state.FlushOnLevel = config.FlushOnLevel;

    if (config.EnableConsole)
    {
        auto consoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        consoleSink->set_formatter(MakeFormatter("[%H:%M:%S.%e] [%n] [%^%*%$] %v"));
        state.Sinks.push_back(std::move(consoleSink));
    }

#ifdef SUFFER_PLATFORM_WINDOWS
    if (config.EnableMsvcOutput)
    {
        auto msvcSink = std::make_shared<spdlog::sinks::msvc_sink_mt>();
        msvcSink->set_formatter(MakeFormatter("[%H:%M:%S.%e] [%n] [%*] %v"));
        state.Sinks.push_back(std::move(msvcSink));
    }
#endif

    if (!config.LogFilePath.empty())
    {
        constexpr auto maxFileSize = static_cast<size_t>(5 * 1024 * 1024); // 5 MB
        constexpr size_t maxFiles = 3;
        auto fileSink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            std::string{ config.LogFilePath }, maxFileSize, maxFiles);
        fileSink->set_formatter(MakeFormatter("[%Y-%m-%d %H:%M:%S.%e] [%n] [%*] %v"));
        state.Sinks.push_back(std::move(fileSink));
    }

    auto callbackSink = std::make_shared<spdlog::sinks::callback_sink_mt>(
        [](const spdlog::details::log_msg& msg)
        {
            auto& state = GetState();
            const std::scoped_lock lock{ state.CallbackMutex };
            if (state.Callback)
            {
                state.Callback(
                    std::string_view{ msg.logger_name.data(), msg.logger_name.size() },
                    FromSpdlogLevel(msg.level),
                    std::string_view{ msg.payload.data(), msg.payload.size() });
            }
        });

    state.Sinks.push_back(std::move(callbackSink));

    state.Initialized = true;
}

std::shared_ptr<spdlog::logger> GetOrCreateLogger(const LogCategory& category)
{
    auto& state = GetState();
    const std::scoped_lock lock{ state.StateMutex };

    if (!state.Initialized)
    {
        InitUnlocked(LogConfig{});
    }

    if (auto it = state.Loggers.find(category.Name); it != state.Loggers.end())
    {
        return it->second;
    }

    auto logger = std::make_shared<spdlog::logger>(
        std::string{ category.Name }, state.Sinks.begin(), state.Sinks.end());

    LogLevel effectiveLevel = std::max(state.GlobalMinLevel, category.DefaultLevel);
    if (auto overrideIt = state.CategoryOverrides.find(category.Name); overrideIt != state.CategoryOverrides.end())
    {
        effectiveLevel = overrideIt->second;
    }

    logger->set_level(ToSpdlogLevel(effectiveLevel));
    logger->flush_on(ToSpdlogLevel(state.FlushOnLevel));

    state.Loggers.emplace(std::string{ category.Name }, logger);
    return logger;
}

}

void Log::Init(const LogConfig& config)
{
    auto& state = GetState();
    const std::scoped_lock lock{ state.StateMutex };
    InitUnlocked(config);
}

void Log::Shutdown()
{
    auto& state = GetState();
    {
        const std::scoped_lock lock{ state.CallbackMutex };
        state.Callback = nullptr;
    }

    {
        const std::scoped_lock lock{ state.StateMutex };
        for (auto& [name, logger] : state.Loggers)
        {
            logger->flush();
        }
        state.Loggers.clear();
        state.CategoryOverrides.clear();
        state.Sinks.clear();
        state.Initialized = false;
    }

    spdlog::shutdown();
}

void Log::SetGlobalLevel(LogLevel level)
{
    auto& state = GetState();
    const std::scoped_lock lock{ state.StateMutex };
    state.GlobalMinLevel = level;
    for (auto& [name, logger] : state.Loggers)
    {
        if (!state.CategoryOverrides.contains(name))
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
    auto& state = GetState();
    const std::scoped_lock lock{ state.StateMutex };
    state.CategoryOverrides[std::string{ categoryName }] = level;

    if (auto it = state.Loggers.find(categoryName); it != state.Loggers.end())
    {
        it->second->set_level(ToSpdlogLevel(level));
    }
}

void Log::SetCallback(LogCallback callback)
{
    auto& state = GetState();
    const std::scoped_lock lock{ state.CallbackMutex };
    state.Callback = std::move(callback);
}

void Log::Write(const LogCategory& category, LogLevel level, std::string_view message)
{
    auto logger = GetOrCreateLogger(category);
    logger->log(ToSpdlogLevel(level), message);
}

}
