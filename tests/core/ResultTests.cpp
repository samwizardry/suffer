// std
#include <string>
#include <utility>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Core.h>
#include <suffer/core/Result.h>

namespace {

suffer::core::Result<int> parsePositive(int value)
{
    if (value <= 0)
    {
        return suffer::core::makeError(suffer::core::ErrorCode::InvalidArgument, "Value must be positive");
    }

    return value * 2;
}

suffer::core::Result<void> validateFlag(bool ok)
{
    if (!ok)
    {
        return suffer::core::makeError(suffer::core::ErrorCode::NotSupported, "Flag is disabled");
    }

    return {};
}

}

TEST_CASE("Result stores value and error states", "[core][Result]")
{
    const auto ok = parsePositive(21);
    REQUIRE(ok.has_value());
    CHECK(*ok == 42);

    const auto err = parsePositive(-5);
    REQUIRE_FALSE(err.has_value());
    CHECK(err.error().code == suffer::core::ErrorCode::InvalidArgument);
    CHECK(err.error().message == "Value must be positive");
}

TEST_CASE("Result<void> works for error-only operations", "[core][Result]")
{
    const auto ok = validateFlag(true);
    CHECK(ok.has_value());

    const auto err = validateFlag(false);
    REQUIRE_FALSE(err.has_value());
    CHECK(err.error().code == suffer::core::ErrorCode::NotSupported);
}

TEST_CASE("Result supports move-only types", "[core][Result]")
{
    suffer::core::Result<suffer::core::Scope<int>> ok = suffer::core::createScope<int>(99);
    REQUIRE(ok.has_value());

    auto ptr = std::move(*ok);
    REQUIRE(ptr != nullptr);
    CHECK(*ptr == 99);
}

TEST_CASE("ErrorCode toString returns readable names", "[core][Result]")
{
    CHECK(suffer::core::toString(suffer::core::ErrorCode::Ok) == "Ok");
    CHECK(suffer::core::toString(suffer::core::ErrorCode::NotFound) == "NotFound");
    CHECK(suffer::core::toString(suffer::core::ErrorCode::CorruptedData) == "CorruptedData");
}
