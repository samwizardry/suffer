// std
#include <algorithm>
#include <cstdint>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Core.h>
#include <suffer/core/containers/SlotMap.h>

namespace {

using TextureHandle = suffer::core::SlotHandle<struct TextureTag>;
using MeshHandle = suffer::core::SlotHandle<struct MeshTag>;
using Body2DHandle = suffer::core::SlotHandle64<struct Body2DTag>;

}

TEST_CASE("SlotMap handles double erase, stale handles and type safety", "[core][SlotMap]")
{
    static_assert(!std::is_same_v<TextureHandle, MeshHandle>);
    static_assert(sizeof(TextureHandle) == sizeof(std::uint32_t));

    suffer::core::SlotMap<TextureHandle, int> textures;
    const TextureHandle h1 = textures.emplace(42);
    const TextureHandle h2 = textures.emplace(99);

    REQUIRE(h1.isValid());
    REQUIRE(textures.isValid(h1));
    REQUIRE(textures.get(h1) == 42);

    REQUIRE(textures.erase(h1));
    REQUIRE_FALSE(textures.isValid(h1));
    REQUIRE_FALSE(textures.erase(h1));
    REQUIRE(textures.tryGet(h1) == nullptr);

    const TextureHandle h3 = textures.emplace(123);
    REQUIRE(h3.index() == h1.index());
    REQUIRE(h3.generation() != h1.generation());
    REQUIRE_FALSE(textures.isValid(h1));
    REQUIRE(textures.isValid(h3));
    REQUIRE(textures.get(h3) == 123);
    REQUIRE(textures.get(h2) == 99);
}

TEST_CASE("SlotHandle supports raw round-trip, ordering and std::hash", "[core][SlotMap]")
{
    const TextureHandle h{ 12345u, 7u };
    CHECK(h.index() == 12345u);
    CHECK(h.generation() == 7u);
    CHECK(TextureHandle::fromRaw(h.raw()) == h);

    const Body2DHandle h64{ 0x12345678u, 0x9ABCDEF0u };
    CHECK(h64.index() == 0x12345678u);
    CHECK(h64.generation() == 0x9ABCDEF0u);
    CHECK(Body2DHandle::fromRaw(h64.raw()) == h64);

    std::unordered_map<TextureHandle, int> metadata;
    metadata[h] = 55;
    CHECK(metadata[TextureHandle::fromRaw(h.raw())] == 55);
}

TEST_CASE("SlotMap works with 64-bit handles", "[core][SlotMap]")
{
    static_assert(sizeof(Body2DHandle) == sizeof(std::uint64_t));

    suffer::core::SlotMap<Body2DHandle, int> bodies;
    const Body2DHandle h = bodies.emplace(777);

    REQUIRE(h.isValid());
    REQUIRE(bodies.isValid(h));
    REQUIRE(bodies.get(h) == 777);
    REQUIRE(bodies.erase(h));
    REQUIRE_FALSE(bodies.erase(h));
    REQUIRE(bodies.empty());
}

TEST_CASE("SlotMap preserves remaining handles across swap-and-pop erasures and iteration", "[core][SlotMap]")
{
    suffer::core::SlotMap<TextureHandle, int> map;
    const TextureHandle h0 = map.insert(10);
    const TextureHandle h1 = map.insert(20);
    const TextureHandle h2 = map.insert(30);
    const TextureHandle h3 = map.insert(40);
    const TextureHandle h4 = map.insert(50);

    // Erase middle, first and last
    REQUIRE(map.erase(h2));
    REQUIRE(map.erase(h0));
    REQUIRE(map.erase(h4));

    CHECK(map.size() == 2);
    CHECK(map.values().size() == 2);
    CHECK_FALSE(map.isValid(h0));
    CHECK_FALSE(map.isValid(h2));
    CHECK_FALSE(map.isValid(h4));

    REQUIRE(map.isValid(h1));
    REQUIRE(map.isValid(h3));
    CHECK(map.get(h1) == 20);
    CHECK(map.get(h3) == 40);

    std::vector<int> denseValues(map.begin(), map.end());
    std::sort(denseValues.begin(), denseValues.end());
    CHECK(denseValues == std::vector<int>{ 20, 40 });
}

TEST_CASE("SlotMap clear invalidates all handles and reuses slots", "[core][SlotMap]")
{
    suffer::core::SlotMap<TextureHandle, int> map;
    map.reserve(16);
    CHECK(map.capacity() >= 16);

    const TextureHandle h1 = map.emplace(1);
    const TextureHandle h2 = map.emplace(2);
    const TextureHandle h3 = map.emplace(3);
    const std::uint32_t slotsBeforeClear = map.slotCount();

    map.clear();
    CHECK(map.empty());
    CHECK(map.size() == 0);
    CHECK_FALSE(map.isValid(h1));
    CHECK_FALSE(map.isValid(h2));
    CHECK_FALSE(map.isValid(h3));
    CHECK(map.tryGet(h1) == nullptr);

    const TextureHandle n1 = map.emplace(101);
    const TextureHandle n2 = map.emplace(102);
    const TextureHandle n3 = map.emplace(103);

    CHECK(map.slotCount() == slotsBeforeClear);
    CHECK(map.get(n1) == 101);
    CHECK(map.get(n2) == 102);
    CHECK(map.get(n3) == 103);
    CHECK_FALSE(map.isValid(h1));
}

TEST_CASE("SlotMap supports move-only payloads, moving the map and generation wrap-around", "[core][SlotMap]")
{
    // Move-only payload across swap-and-pop + moving the SlotMap itself
    {
        suffer::core::SlotMap<TextureHandle, suffer::core::Scope<int>> map;
        const TextureHandle h1 = map.insert(suffer::core::createScope<int>(10));
        const TextureHandle h2 = map.insert(suffer::core::createScope<int>(20));
        const TextureHandle h3 = map.insert(suffer::core::createScope<int>(30));

        REQUIRE(map.erase(h1));

        suffer::core::SlotMap<TextureHandle, suffer::core::Scope<int>> moved{ std::move(map) };
        REQUIRE(moved.size() == 2);
        REQUIRE(moved.isValid(h2));
        REQUIRE(moved.isValid(h3));
        CHECK(*moved.get(h2) == 20);
        CHECK(*moved.get(h3) == 30);
    }

    // 12-bit generation wraps from 4095 -> 1 (never 0)
    {
        suffer::core::SlotMap<TextureHandle, int> map;
        for (int i = 0; i < 4200; ++i)
        {
            const TextureHandle h = map.emplace(i);
            REQUIRE(h.isValid());
            REQUIRE(h.generation() != 0u);
            REQUIRE(map.get(h) == i);
            REQUIRE(map.erase(h));
        }
        CHECK(map.slotCount() == 1);
    }
}
