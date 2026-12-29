// std
#include <string>
#include <string_view>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Log.h>

namespace {

struct LogTestGuard
{
    explicit LogTestGuard(const suffer::core::LogConfig& config)
    {
        suffer::core::Log::init(config);
    }

    ~LogTestGuard()
    {
        suffer::core::Log::shutdown();
    }

    LogTestGuard(const LogTestGuard&) = delete;
    LogTestGuard& operator=(const LogTestGuard&) = delete;
    LogTestGuard(LogTestGuard&&) = delete;
    LogTestGuard& operator=(LogTestGuard&&) = delete;
};

struct CapturedLog
{
    std::string category;
    suffer::core::LogLevel level;
    std::string message;
};

}

TEST_CASE("Log callback captures messages and respects global and category level filters", "[core][Log]")
{
    using suffer::core::Log;
    using suffer::core::LogCategory;
    using suffer::core::LogLevel;

    const LogTestGuard guard{ { .minLevel = LogLevel::Info, .enableConsole = false } };

    std::vector<CapturedLog> captured;
    Log::setCallback([&](std::string_view category, LogLevel level, std::string_view message)
        {
            captured.push_back(CapturedLog{
                .category = std::string{ category },
                .level = level,
                .message = std::string{ message }
                });
        });

    constexpr LogCategory testCat{ .name = "TestCat" };

    // Below global Info -> filtered out
    Log::write(testCat, LogLevel::Debug, "hidden debug");
    CHECK(captured.empty());

    // Info passes
    Log::write(testCat, LogLevel::Info, "hello {}", 42);
    REQUIRE(captured.size() == 1);
    CHECK(captured[0].category == "TestCat");
    CHECK(captured[0].level == LogLevel::Info);
    CHECK(captured[0].message == "hello 42");

    // Category override takes priority over global level
    Log::setCategoryLevel(testCat, LogLevel::Error);
    Log::write(testCat, LogLevel::Warn, "filtered warn");
    CHECK(captured.size() == 1);

    Log::write(testCat, LogLevel::Error, "visible error");
    REQUIRE(captured.size() == 2);
    CHECK(captured[1].level == LogLevel::Error);
    CHECK(captured[1].message == "visible error");
}
