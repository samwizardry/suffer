#include <catch2/catch_test_macros.hpp>
#include <suffer/core/SlotMap.h>

TEST_CASE("SlotMap insert, get and erase", "[core][slotmap]")
{
    suffer::core::SlotMap<int> map;

    const auto h1 = map.pushBack(42);
    REQUIRE(map.isValid(h1));
    REQUIRE(map.get(h1) == 42);

    SECTION("erased handle becomes invalid and stale after reuse")
    {
        REQUIRE(map.erase(h1));
        REQUIRE_FALSE(map.isValid(h1));

        const auto h2 = map.pushBack(99);
        REQUIRE(map.isValid(h2));
        REQUIRE_FALSE(map.isValid(h1)); // проверка generation!
        REQUIRE(map.get(h2) == 99);

        REQUIRE_FALSE(map.erase(h1));
        REQUIRE(map.count() == 1);
        REQUIRE(map.isValid(h2));
        REQUIRE(map.get(h2) == 99);
    }
}
