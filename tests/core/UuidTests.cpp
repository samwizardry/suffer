// std
#include <format>
#include <string>
#include <unordered_set>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Result.h>
#include <suffer/core/Uuid.h>

using suffer::core::ErrorCode;
using suffer::core::Uuid;

TEST_CASE("Default Uuid is nil and invalid", "[core][Uuid]")
{
    constexpr Uuid nil{};
    static_assert(!nil.isValid());
    CHECK(nil.toString() == "00000000-0000-0000-0000-000000000000");

    const auto parsed = Uuid::fromString("00000000-0000-0000-0000-000000000000");
    REQUIRE(parsed.has_value());
    CHECK(*parsed == nil);
}

TEST_CASE("Uuid v4 sets RFC 9562 version and variant bits", "[core][Uuid]")
{
    std::unordered_set<Uuid> unique;
    for (int i = 0; i < 128; ++i)
    {
        const Uuid id = Uuid::generateV4();
        REQUIRE(id.isValid());
        CHECK(id.version() == 4u);
        CHECK((id.bytes()[8] & 0xC0u) == 0x80u);
        CHECK(unique.insert(id).second);
    }
}

TEST_CASE("Uuid v7 is monotonic and sets RFC 9562 version and variant bits", "[core][Uuid]")
{
    Uuid prev = Uuid::generateV7();
    REQUIRE(prev.isValid());
    CHECK(prev.version() == 7u);
    CHECK((prev.bytes()[8] & 0xC0u) == 0x80u);

    for (int i = 0; i < 256; ++i)
    {
        const Uuid next = Uuid::generateV7();
        REQUIRE(next.isValid());
        CHECK(next.version() == 7u);
        CHECK((next.bytes()[8] & 0xC0u) == 0x80u);
        CHECK(prev < next);
        prev = next;
    }
}

TEST_CASE("Uuid string round-trip, case-insensitivity and error handling", "[core][Uuid]")
{
    const Uuid original = Uuid::generateV4();
    const std::string text = original.toString();
    CHECK(text.size() == Uuid::StringLength);
    CHECK(std::format("{}", original) == text);

    const auto parsed = Uuid::fromString(text);
    REQUIRE(parsed.has_value());
    CHECK(*parsed == original);

    const auto upper = Uuid::fromString("550E8400-E29B-41D4-A716-446655440000");
    REQUIRE(upper.has_value());
    CHECK(upper->toString() == "550e8400-e29b-41d4-a716-446655440000");

    const auto tooShort = Uuid::fromString("550e8400-e29b-41d4-a716");
    REQUIRE_FALSE(tooShort.has_value());
    CHECK(tooShort.error().code == ErrorCode::InvalidArgument);

    const auto badHyphen = Uuid::fromString("550e8400_e29b-41d4-a716-446655440000");
    REQUIRE_FALSE(badHyphen.has_value());
    CHECK(badHyphen.error().code == ErrorCode::InvalidArgument);

    const auto badHex = Uuid::fromString("550e8400-e29b-41d4-a716-44665544000g");
    REQUIRE_FALSE(badHex.has_value());
    CHECK(badHex.error().code == ErrorCode::InvalidArgument);
}
