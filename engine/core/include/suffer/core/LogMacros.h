#pragma once

#include "suffer/core/CoreMacros.h"

// NOLINTBEGIN(cppcoreguidelines-macro-usage)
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
#elif defined(SUFFER_CONFIG_DEVELOPMENT)
#define SUFFER_LOG_ACTIVE_LEVEL SUFFER_LOG_LEVEL_INFO
#elif defined(SUFFER_CONFIG_SHIPPING)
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
// NOLINTEND(cppcoreguidelines-macro-usage)
