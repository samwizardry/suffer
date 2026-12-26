#include <suffer/core/Log.h>

#include <algorithm>
#include <cstddef>
#include <ctime>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <suffer/core/Core.h>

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
    std::mutex stateMutex;
    bool initialized = false;
    LogLevel globalMinLevel = LogLevel::Verbose;
    LogLevel flushOnLevel = LogLevel::Error;
    std::vector<spdlog::sink_ptr> sinks;
    std::map<std::string, core::Ref<spdlog::logger>, std::less<>> loggers;
    std::map<std::string, LogLevel, std::less<>> categoryOverrides;

    std::mutex callbackMutex;
    LogCallback callback;
};

LogState& getState()
{
    static LogState s_state;
    return s_state;
}

spdlog::level::level_enum toSpdlogLevel(LogLevel level) noexcept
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
    default:                return spdlog::level::info;
    }
}

LogLevel fromSpdlogLevel(spdlog::level::level_enum level) noexcept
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
        : m_short{ isShort }
    {
    }

    void format(const spdlog::details::log_msg& msg, [[maybe_unused]] const std::tm& tm, spdlog::memory_buf_t& dest) override
    {
        std::string_view name = m_short ? "INF" : "INFO";
        switch (msg.level)
        {
        case spdlog::level::trace:    name = m_short ? "VRB" : "VERBOSE"; break;
        case spdlog::level::debug:    name = m_short ? "DBG" : "DEBUG";   break;
        case spdlog::level::info:     name = m_short ? "INF" : "INFO";    break;
        case spdlog::level::warn:     name = m_short ? "WRN" : "WARNING"; break;
        case spdlog::level::err:      name = m_short ? "ERR" : "ERROR";   break;
        case spdlog::level::critical: name = m_short ? "FTL" : "FATAL";   break;
        case spdlog::level::off:      name = "OFF";                       break;
        default: break;
        }
        dest.append(std::to_address(name.begin()), std::to_address(name.end()));
    }

    [[nodiscard]] Scope<custom_flag_formatter> clone() const override
    {
        return createScope<LevelNameFormatter>(m_short);
    }

private:
    bool m_short = false;
};

core::Scope<spdlog::formatter> makeFormatter(std::string pattern)
{
    auto formatter = createScope<spdlog::pattern_formatter>();
    formatter->add_flag<LevelNameFormatter>('*', false);
    formatter->add_flag<LevelNameFormatter>('k', true);
    formatter->set_pattern(std::move(pattern));
    return formatter;
}

void initUnlocked(const LogConfig& config)
{
    auto& state = getState();
    state.sinks.clear();
    state.loggers.clear();
    state.globalMinLevel = config.minLevel;
    state.flushOnLevel = config.flushOnLevel;

    if (config.enableConsole)
    {
        auto consoleSink = core::createRef<spdlog::sinks::stdout_color_sink_mt>();
        consoleSink->set_formatter(makeFormatter("[%H:%M:%S.%e] [%n] [%^%*%$] %v"));
        state.sinks.push_back(std::move(consoleSink));
    }

#ifdef SUFFER_PLATFORM_WINDOWS
    if (config.enableMsvcOutput)
    {
        auto msvcSink = core::createRef<spdlog::sinks::msvc_sink_mt>();
        msvcSink->set_formatter(makeFormatter("[%H:%M:%S.%e] [%n] [%*] %v"));
        state.sinks.push_back(std::move(msvcSink));
    }
#endif

    if (!config.logFilePath.empty())
    {
        constexpr auto maxFileSize = static_cast<std::size_t>(5 * 1024 * 1024); // 5 MB
        constexpr std::size_t maxFiles = 3;
        auto fileSink = core::createRef<spdlog::sinks::rotating_file_sink_mt>(
            std::string{ config.logFilePath }, maxFileSize, maxFiles);
        fileSink->set_formatter(makeFormatter("[%Y-%m-%d %H:%M:%S.%e] [%n] [%*] %v"));
        state.sinks.push_back(std::move(fileSink));
    }

    auto callbackSink = core::createRef<spdlog::sinks::callback_sink_mt>(
        [](const spdlog::details::log_msg& msg)
        {
            auto& state = getState();
            const std::scoped_lock lock{ state.callbackMutex };
            if (state.callback)
            {
                state.callback(
                    std::string_view{ msg.logger_name.data(), msg.logger_name.size() },
                    fromSpdlogLevel(msg.level),
                    std::string_view{ msg.payload.data(), msg.payload.size() });
            }
        });

    state.sinks.push_back(std::move(callbackSink));

    state.initialized = true;
}

core::Ref<spdlog::logger> getOrCreateLogger(const LogCategory& category)
{
    auto& state = getState();
    const std::scoped_lock lock{ state.stateMutex };

    if (!state.initialized)
    {
        initUnlocked(LogConfig{});
    }

    if (auto it = state.loggers.find(category.name); it != state.loggers.end())
    {
        return it->second;
    }

    auto logger = core::createRef<spdlog::logger>(
        std::string{ category.name }, state.sinks.begin(), state.sinks.end());

    LogLevel effectiveLevel = std::max(state.globalMinLevel, category.defaultLevel);
    if (auto overrideIt = state.categoryOverrides.find(category.name); overrideIt != state.categoryOverrides.end())
    {
        effectiveLevel = overrideIt->second;
    }

    logger->set_level(toSpdlogLevel(effectiveLevel));
    logger->flush_on(toSpdlogLevel(state.flushOnLevel));

    state.loggers.emplace(std::string{ category.name }, logger);
    return logger;
}

} // namespace

void Log::init(const LogConfig& config)
{
    auto& state = getState();
    const std::scoped_lock lock{ state.stateMutex };
    initUnlocked(config);
}

void Log::shutdown()
{
    auto& state = getState();
    {
        const std::scoped_lock lock{ state.callbackMutex };
        state.callback = nullptr;
    }

    {
        const std::scoped_lock lock{ state.stateMutex };
        for (auto& [name, logger] : state.loggers)
        {
            logger->flush();
        }
        state.loggers.clear();
        state.categoryOverrides.clear();
        state.sinks.clear();
        state.initialized = false;
    }

    spdlog::shutdown();
}

void Log::setGlobalLevel(LogLevel level)
{
    auto& state = getState();
    const std::scoped_lock lock{ state.stateMutex };
    state.globalMinLevel = level;
    for (auto& [name, logger] : state.loggers)
    {
        if (!state.categoryOverrides.contains(name))
        {
            logger->set_level(toSpdlogLevel(level));
        }
    }
}

void Log::setCategoryLevel(const LogCategory& category, LogLevel level)
{
    setCategoryLevel(category.name, level);
}

void Log::setCategoryLevel(std::string_view categoryName, LogLevel level)
{
    auto& state = getState();
    const std::scoped_lock lock{ state.stateMutex };
    state.categoryOverrides[std::string{ categoryName }] = level;

    if (auto it = state.loggers.find(categoryName); it != state.loggers.end())
    {
        it->second->set_level(toSpdlogLevel(level));
    }
}

void Log::setCallback(LogCallback callback)
{
    auto& state = getState();
    const std::scoped_lock lock{ state.callbackMutex };
    state.callback = std::move(callback);
}

void Log::write(const LogCategory& category, LogLevel level, std::string_view message)
{
    auto logger = getOrCreateLogger(category);
    logger->log(toSpdlogLevel(level), message);
}

} // namespace suffer::core
