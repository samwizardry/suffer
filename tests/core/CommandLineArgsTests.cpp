// std
#include <array>
#include <string_view>

// deps
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/CommandLineArgs.h>

TEST_CASE("CommandLineArgs parses flags, key-value options and positional args", "[core][CommandLineArgs]")
{
    using suffer::core::CommandLineArgs;

    constexpr std::array<std::string_view, 7> rawArgs{
        "--no-vsync",
        "--shaders=C:/game/shaders",
        "--empty=",
        "arena_01",
        "--port=7777",
        "--",
        "--literal-positional"
    };

    const CommandLineArgs args = CommandLineArgs::parse(rawArgs);

    CHECK(args.hasFlag("no-vsync"));
    CHECK(args.hasFlag("shaders"));
    CHECK(args.hasFlag("empty"));
    CHECK_FALSE(args.hasFlag("missing"));

    CHECK_FALSE(args.getString("no-vsync").has_value());
    CHECK(args.getString("shaders") == "C:/game/shaders");
    CHECK(args.getString("empty") == "");
    CHECK(args.getUInt("port") == 7777u);

    REQUIRE(args.positional().size() == 2u);
    CHECK(args.positional()[0] == "arena_01");
    CHECK(args.positional()[1] == "--literal-positional");
}

TEST_CASE("CommandLineArgs duplicate option uses last value", "[core][CommandLineArgs]")
{
    using suffer::core::CommandLineArgs;

    constexpr std::array<std::string_view, 3> rawArgs{
        "--port=7777",
        "--port=8888",
        "--flag=1"
    };

    const CommandLineArgs args = CommandLineArgs::parse(rawArgs);
    CHECK(args.getUInt("port") == 8888u);
    CHECK(args.getInt("flag") == 1);
}

TEST_CASE("CommandLineArgs parses numbers strictly and rejects invalid input", "[core][CommandLineArgs]")
{
    using Catch::Approx;
    using suffer::core::CommandLineArgs;

    constexpr std::array<std::string_view, 8> rawArgs{
        "--neg=-42",
        "--uint=1234567890123",
        "--dt=0.0166667",
        "--garbage=123abc",
        "--empty=",
        "--nan=nan",
        "--inf=inf",
        "--spaces= 42"
    };

    const CommandLineArgs args = CommandLineArgs::parse(rawArgs);

    CHECK(args.getInt("neg") == -42);
    CHECK_FALSE(args.getUInt("neg").has_value());
    CHECK(args.getUInt("uint") == 1234567890123ULL);

    const auto dt = args.getDouble("dt");
    REQUIRE(dt.has_value());
    if (dt.has_value())
    {
        CHECK(*dt == Approx(0.0166667));
    }

    CHECK_FALSE(args.getInt("garbage").has_value());
    CHECK_FALSE(args.getUInt("garbage").has_value());
    CHECK_FALSE(args.getDouble("garbage").has_value());
    CHECK_FALSE(args.getInt("empty").has_value());
    CHECK_FALSE(args.getDouble("nan").has_value());
    CHECK_FALSE(args.getDouble("inf").has_value());
    CHECK_FALSE(args.getInt("spaces").has_value());
}

TEST_CASE("CommandLineArgs parses argc/argv and reports unknown options", "[core][CommandLineArgs]")
{
    using suffer::core::CommandLineArgs;

    const CommandLineArgs empty = CommandLineArgs::parse(0, nullptr);
    CHECK(empty.programName().empty());
    CHECK(empty.positional().empty());

    const char* argv[] = { "server.exe", "--tickrate=60", "--typo=1", "--gpu-validation" };
    const CommandLineArgs args = CommandLineArgs::parse(4, argv);

    CHECK(args.programName() == "server.exe");
    CHECK(args.getUInt("tickrate") == 60u);
    CHECK(args.hasFlag("gpu-validation"));

    constexpr std::array<std::string_view, 2> known{ "tickrate", "max-ticks" };
    const auto unknown = args.getUnknownOptions(known);
    REQUIRE(unknown.size() == 2u);
    CHECK(unknown[0] == "typo");
    CHECK(unknown[1] == "gpu-validation");
}
