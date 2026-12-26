// std
#include <cstdint>
#include <type_traits>

// deps
#include <catch2/catch_test_macros.hpp>

// sut
#include <suffer/core/SlotMap.h>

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
    const TextureHandle h1 = textures.emplaceBack(42);
    const TextureHandle h2 = textures.emplaceBack(99);

    REQUIRE(h1.isValid());
    REQUIRE(textures.isValid(h1));
    REQUIRE(textures.get(h1) == 42);

    REQUIRE(textures.erase(h1));
    REQUIRE_FALSE(textures.isValid(h1));
    REQUIRE_FALSE(textures.erase(h1));
    REQUIRE(textures.tryGet(h1) == nullptr);

    const TextureHandle h3 = textures.emplaceBack(123);
    REQUIRE(h3.index == h1.index);
    REQUIRE(h3.generation != h1.generation);
    REQUIRE_FALSE(textures.isValid(h1));
    REQUIRE(textures.isValid(h3));
    REQUIRE(textures.get(h3) == 123);
    REQUIRE(textures.get(h2) == 99);
}

TEST_CASE("SlotMap works with 64-bit handles", "[core][SlotMap]")
{
    static_assert(sizeof(Body2DHandle) == sizeof(std::uint64_t));

    suffer::core::SlotMap<Body2DHandle, int> bodies;
    const Body2DHandle h = bodies.emplaceBack(777);

    REQUIRE(h.isValid());
    REQUIRE(bodies.isValid(h));
    REQUIRE(bodies.get(h) == 777);
    REQUIRE(bodies.erase(h));
    REQUIRE_FALSE(bodies.erase(h));
    REQUIRE(bodies.empty());
}
