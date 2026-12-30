// std
#include <algorithm>
#include <cstdint>
#include <cstddef>
#include <string>
#include <type_traits>
#include <utility>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Core.h>
#include <suffer/core/containers/SmallVector.h>

using suffer::core::Scope;
using suffer::core::SmallVector;

namespace {

struct Tracked
{
    inline static int alive{ 0 };
    inline static int copies{ 0 };
    inline static int moves{ 0 };

    int value{ 0 };

    explicit Tracked(int v) noexcept
        : value{ v }
    {
        ++alive;
    }

    Tracked(const Tracked& other) noexcept
        : value{ other.value }
    {
        ++alive;
        ++copies;
    }

    Tracked(Tracked&& other) noexcept
        : value{ other.value }
    {
        other.value = -1;
        ++alive;
        ++moves;
    }

    Tracked& operator=(const Tracked& other) noexcept
    {
        value = other.value;
        ++copies;
        return *this;
    }

    Tracked& operator=(Tracked&& other) noexcept
    {
        value = other.value;
        other.value = -1;
        ++moves;
        return *this;
    }

    ~Tracked() noexcept
    {
        --alive;
    }

    static void resetCounters() noexcept
    {
        alive = 0;
        copies = 0;
        moves = 0;
    }

    bool operator==(const Tracked&) const noexcept = default;
};

struct alignas(64) OverAligned
{
    std::uint64_t data{ 0 };
    std::uint64_t padding[7]{};
};

}

TEST_CASE("SmallVector stays inline up to InlineCapacity then spills to heap", "[core][SmallVector]")
{
    SmallVector<int, 4> vec{};
    CHECK(vec.empty());
    CHECK(vec.size() == 0);
    CHECK(vec.capacity() == 4);
    CHECK(vec.isInline());

    for (int i = 1; i <= 4; ++i)
    {
        vec.pushBack(i * 10);
    }

    CHECK(vec.isInline());
    CHECK(vec.size() == 4);
    CHECK(vec.front() == 10);
    CHECK(vec.back() == 40);

    vec.pushBack(50);
    CHECK_FALSE(vec.isInline());
    CHECK(vec.size() == 5);
    CHECK(vec.capacity() >= 5);

    for (int i = 0; i < 5; ++i)
    {
        CHECK(vec[static_cast<std::size_t>(i)] == (i + 1) * 10);
    }

    vec.popBack();
    CHECK(vec.size() == 4);
    CHECK(vec.back() == 40);

    vec.clear();
    CHECK(vec.empty());
    CHECK_FALSE(vec.isInline());
}

TEST_CASE("SmallVector manages non-trivial and non-default-constructible lifetimes cleanly", "[core][SmallVector]")
{
    Tracked::resetCounters();

    {
        SmallVector<Tracked, 3> vec{};
        vec.emplaceBack(1);
        vec.emplaceBack(2);
        vec.emplaceBack(3);
        CHECK(vec.isInline());
        CHECK(Tracked::alive == 3);

        // Spill to heap
        vec.emplaceBack(4);
        CHECK_FALSE(vec.isInline());
        CHECK(Tracked::alive == 4);
        CHECK(vec[0].value == 1);
        CHECK(vec[3].value == 4);

        vec.popBack();
        CHECK(Tracked::alive == 3);

        vec.clear();
        CHECK(Tracked::alive == 0);
    }

    CHECK(Tracked::alive == 0);
}

TEST_CASE("SmallVector copy and move cover all inline/heap combinations", "[core][SmallVector]")
{
    Tracked::resetCounters();

    {
        // Copy inline -> inline
        SmallVector<Tracked, 3> inlineA{};
        inlineA.emplaceBack(10);
        inlineA.emplaceBack(20);

        SmallVector<Tracked, 3> copyInline{ inlineA };
        CHECK(copyInline.isInline());
        CHECK(copyInline == inlineA);

        // Copy heap -> heap
        SmallVector<Tracked, 3> heapA{};
        for (int i = 0; i < 6; ++i)
        {
            heapA.emplaceBack(i);
        }
        CHECK_FALSE(heapA.isInline());

        SmallVector<Tracked, 3> copyHeap{ heapA };
        CHECK_FALSE(copyHeap.isInline());
        CHECK(copyHeap == heapA);

        // Self-assignment
        auto* selfPtr = &copyHeap;
        copyHeap = *selfPtr;
        CHECK(copyHeap == heapA);

        // Move inline -> inline
        SmallVector<Tracked, 3> movedFromInline{ std::move(copyInline) };
        CHECK(movedFromInline.isInline());
        CHECK(movedFromInline.size() == 2);
        CHECK(movedFromInline[1].value == 20);
        CHECK(copyInline.empty()); // NOLINT(bugprone-use-after-move,clang-analyzer-cplusplus.Move)

        // Move heap -> heap (steals pointer with 0 element moves)
        const int movesBefore = Tracked::moves;
        const Tracked* oldData = copyHeap.data();
        SmallVector<Tracked, 3> movedFromHeap{ std::move(copyHeap) };
        CHECK(movedFromHeap.data() == oldData);
        CHECK(Tracked::moves == movesBefore);
        CHECK(copyHeap.isInline()); // NOLINT(bugprone-use-after-move,clang-analyzer-cplusplus.Move)
        CHECK(copyHeap.empty()); // NOLINT(bugprone-use-after-move,clang-analyzer-cplusplus.Move)

        // Move-assign heap = inline
        movedFromHeap = std::move(movedFromInline);
        CHECK(movedFromHeap.isInline());
        CHECK(movedFromHeap.size() == 2);
        CHECK(movedFromHeap[0].value == 10);

        // Move-assign inline = heap
        movedFromInline = std::move(heapA);
        CHECK_FALSE(movedFromInline.isInline());
        CHECK(movedFromInline.size() == 6);
    }

    CHECK(Tracked::alive == 0);
}

TEST_CASE("SmallVector supports move-only types", "[core][SmallVector]")
{
    static_assert(!std::is_copy_constructible_v<SmallVector<Scope<int>, 2>>);
    static_assert(std::is_move_constructible_v<SmallVector<Scope<int>, 2>>);

    SmallVector<Scope<int>, 2> vec{};
    vec.pushBack(suffer::core::createScope<int>(1));
    vec.pushBack(suffer::core::createScope<int>(2));
    CHECK(vec.isInline());

    vec.pushBack(suffer::core::createScope<int>(3));
    CHECK_FALSE(vec.isInline());
    CHECK(*vec[0] == 1);
    CHECK(*vec[1] == 2);
    CHECK(*vec[2] == 3);

    SmallVector<Scope<int>, 2> moved{ std::move(vec) };
    CHECK(moved.size() == 3);
    CHECK(*moved[2] == 3);
}

TEST_CASE("SmallVector handles aliased pushBack during reallocation", "[core][SmallVector]")
{
    SmallVector<std::string, 2> vec{};
    vec.emplaceBack("alpha_long_string_to_avoid_sso_1234567890");
    vec.emplaceBack("beta_long_string_to_avoid_sso_1234567890");

    // Inline -> heap reallocation with reference to vec[0]
    vec.pushBack(vec[0]);
    CHECK_FALSE(vec.isInline());
    REQUIRE(vec.size() == 3);
    CHECK(vec[2] == vec[0]);

    // Fill heap capacity and trigger heap -> heap reallocation with vec[1]
    while (vec.size() < vec.capacity())
    {
        vec.emplaceBack("filler");
    }
    const std::string expected = vec[1];
    vec.pushBack(vec[1]);
    CHECK(vec.back() == expected);
}

TEST_CASE("SmallVector supports STL algorithms, initializer_list and over-aligned types", "[core][SmallVector]")
{
    SmallVector<int, 4> vec{ 4, 1, 3, 2 };
    CHECK(vec.isInline());

    std::sort(vec.begin(), vec.end());
    CHECK(vec == SmallVector<int, 4>{ 1, 2, 3, 4 });
    CHECK(vec.span().size() == 4);

    SmallVector<OverAligned, 2> aligned{};
    aligned.emplaceBack(1ull);
    aligned.emplaceBack(2ull);
    CHECK((reinterpret_cast<std::uintptr_t>(aligned.data()) % 64u) == 0u);

    aligned.emplaceBack(3ull);
    CHECK_FALSE(aligned.isInline());
    CHECK((reinterpret_cast<std::uintptr_t>(aligned.data()) % 64u) == 0u);
    CHECK(aligned[2].data == 3ull);
}
