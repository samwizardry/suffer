// std
#include <array>
#include <cstddef>
#include <span>
#include <string_view>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Hash.h>

TEST_CASE("fnv1a64 matches official test vectors", "[core][Hash]")
{
    static_assert(suffer::core::fnv1a64("") == 0xCBF29CE484222325ull);
    static_assert(suffer::core::fnv1a64("a") == 0xAF63DC4C8601EC8Cull);
    static_assert(suffer::core::fnv1a64("foobar") == 0x85944171F73967E8ull);

    CHECK(suffer::core::fnv1a64(std::span<const std::byte>{}) == 0xCBF29CE484222325ull);

    constexpr std::string_view text{ "foobar" };
    const auto bytes = std::as_bytes(std::span{ text.data(), text.size() });
    CHECK(suffer::core::fnv1a64(bytes) == suffer::core::fnv1a64(text));
}

TEST_CASE("xxHash64 matches official test vectors", "[core][Hash]")
{
    CHECK(suffer::core::xxHash64("") == 0xEF46DB3751D8E999ull);
    CHECK(suffer::core::xxHash64("", 0x9E3779B1ull) == 0xAC75FDA2929B17EFull);
    CHECK(suffer::core::xxHash64("abc") == 0x44BC2CF5AD770999ull);
    CHECK(suffer::core::xxHash64("test") == 0x4FDCCA5DDB678139ull);
    CHECK(suffer::core::xxHash64("1234567890") == 0xA9D4D4132EFF23B6ull);
    CHECK(suffer::core::xxHash64("hello world") == 0x45AB6734B21E6968ull);
    CHECK(suffer::core::xxHash64("The quick brown fox jumps over the lazy dog") == 0x0B242D361FDA71BCull);
    CHECK(suffer::core::xxHash64(std::span<const std::byte>{}) == 0xEF46DB3751D8E999ull);

    constexpr std::string_view phrase{ "The quick brown fox jumps over the lazy dog" };
    const auto bytes = std::as_bytes(std::span{ phrase.data(), phrase.size() });
    CHECK(suffer::core::xxHash64(bytes) == 0x0B242D361FDA71BCull);
}

TEST_CASE("Hash handles high-bit bytes consistently between char and std::byte", "[core][Hash]")
{
    constexpr std::array<char, 4> signedChars{
        static_cast<char>(0x80),
        static_cast<char>(0xC3),
        static_cast<char>(0xFE),
        static_cast<char>(0xFF)
    };
    const std::string_view sv{ signedChars.data(), signedChars.size() };
    const auto bytes = std::as_bytes(std::span{ signedChars });

    CHECK(suffer::core::fnv1a64(sv) == suffer::core::fnv1a64(bytes));
    CHECK(suffer::core::xxHash64(sv) == suffer::core::xxHash64(bytes));
}

TEST_CASE("hashCombine and hashValues are deterministic and order-sensitive", "[core][Hash]")
{
    const std::size_t h1 = suffer::core::hashValues(1, 2, std::string_view{ "shader" });
    const std::size_t h2 = suffer::core::hashValues(1, 2, std::string_view{ "shader" });
    const std::size_t hSwapped = suffer::core::hashValues(2, 1, std::string_view{ "shader" });

    CHECK(h1 == h2);
    CHECK(h1 != hSwapped);
}
