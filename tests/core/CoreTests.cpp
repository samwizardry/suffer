// std
#include <cstdint>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Core.h>

namespace {

enum class TestFlags : std::uint8_t
{
    None = 0,
    Read = 1u << 0u,
    Write = 1u << 1u,
    Execute = 1u << 2u
};

}

template <>
inline constexpr bool suffer::core::EnableBitmaskOperators<TestFlags> = true;

TEST_CASE("alignUp aligns offsets to power-of-two boundaries", "[core][Core]")
{
    using suffer::core::alignUp;

    static_assert(alignUp(0, 16) == 0);
    static_assert(alignUp(1, 16) == 16);
    static_assert(alignUp(15, 16) == 16);
    static_assert(alignUp(16, 16) == 16);
    static_assert(alignUp(17, 16) == 32);
    static_assert(alignUp(100, 64) == 128);
    static_assert(alignUp(4097, 4096) == 8192);

    CHECK(alignUp(0, 1) == 0);
    CHECK(alignUp(7, 4) == 8);
    CHECK(alignUp(64, 64) == 64);
}

TEST_CASE("BitmaskEnum operators and helpers work on uint8_t enums", "[core][Core]")
{
    using suffer::core::clearFlag;
    using suffer::core::hasFlag;

    TestFlags flags = TestFlags::None;
    CHECK_FALSE(hasFlag(flags, TestFlags::Read));

    flags |= TestFlags::Read | TestFlags::Write;
    CHECK(hasFlag(flags, TestFlags::Read));
    CHECK(hasFlag(flags, TestFlags::Write));
    CHECK(hasFlag(flags, TestFlags::Read | TestFlags::Write));
    CHECK_FALSE(hasFlag(flags, TestFlags::Execute));

    clearFlag(flags, TestFlags::Read);
    CHECK_FALSE(hasFlag(flags, TestFlags::Read));
    CHECK(hasFlag(flags, TestFlags::Write));

    flags &= ~TestFlags::Write;
    CHECK(flags == TestFlags::None);
}
