// std
#include <cstddef>
#include <cstdint>
#include <utility>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/memory/LinearAllocator.h>

using suffer::core::LinearAllocator;
using suffer::core::LinearScratchScope;

namespace {

struct alignas(32) AlignedPod
{
    std::uint64_t a{ 0 };
    std::uint64_t b{ 0 };
    std::uint64_t c{ 0 };
    std::uint64_t d{ 0 };
};

}

TEST_CASE("LinearAllocator aligns allocations and tracks usage and peak", "[core][LinearAllocator]")
{
    LinearAllocator arena{ 1024 };
    CHECK(arena.capacity() == 1024);
    CHECK(arena.used() == 0);
    CHECK(arena.remaining() == 1024);
    CHECK(arena.peakUsage() == 0);

    void* p1 = arena.allocateBytes(1, 1);
    REQUIRE(p1 != nullptr);
    CHECK(arena.used() == 1);

    AlignedPod* pod = arena.allocate<AlignedPod>(10ull, 20ull);
    REQUIRE(pod != nullptr);
    CHECK((reinterpret_cast<std::uintptr_t>(pod) % 32u) == 0u);
    CHECK(pod->a == 10ull);
    CHECK(pod->b == 20ull);

    auto arr = arena.allocateArray<std::uint32_t>(8);
    REQUIRE(arr.size() == 8);
    for (std::uint32_t i = 0; i < 8; ++i)
    {
        arr[i] = i * 3u;
    }
    CHECK(arr[7] == 21u);
    CHECK(arena.allocateArray<int>(0).empty());

    const std::size_t peakBeforeReset = arena.used();
    arena.reset();
    CHECK(arena.used() == 0);
    CHECK(arena.remaining() == 1024);
    CHECK(arena.peakUsage() == peakBeforeReset);
}

TEST_CASE("LinearScratchScope rewinds offset cleanly and supports move", "[core][LinearAllocator]")
{
    LinearAllocator arena{ 512 };
    auto* persistent = arena.allocate<std::uint64_t>(0xCAFEBABEull);
    REQUIRE(persistent != nullptr);
    const std::size_t afterPersistent = arena.used();

    {
        const LinearScratchScope scratch{ arena };
        auto temp = arena.allocateArray<std::uint64_t>(16);
        REQUIRE(temp.size() == 16);
        CHECK(arena.used() > afterPersistent);
    }

    CHECK(arena.used() == afterPersistent);
    CHECK(*persistent == 0xCAFEBABEull);

    LinearAllocator moved{ std::move(arena) };
    CHECK(arena.capacity() == 0); // NOLINT(bugprone-use-after-move,clang-analyzer-cplusplus.Move)
    CHECK(moved.capacity() == 512);
    CHECK(moved.used() == afterPersistent);
}
