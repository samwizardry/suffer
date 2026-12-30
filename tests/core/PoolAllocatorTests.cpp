// std
#include <cstdint>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Core.h>
#include <suffer/core/memory/PoolAllocator.h>

using suffer::core::ObjectPool;
using suffer::core::PoolAllocator;

namespace {

struct alignas(64) AlignedBlock
{
    std::uint64_t values[8]{};
};

struct TrackedObject
{
    inline static int alive{ 0 };

    int id{ 0 };
    suffer::core::Scope<int> owned;

    explicit TrackedObject(int i)
        : id{ i }
        , owned{ suffer::core::createScope<int>(i * 10) }
    {
        ++alive;
    }

    ~TrackedObject() noexcept
    {
        --alive;
    }

    TrackedObject(const TrackedObject&) = delete;
    TrackedObject& operator=(const TrackedObject&) = delete;
    TrackedObject(TrackedObject&&) = delete;
    TrackedObject& operator=(TrackedObject&&) = delete;
};

}

TEST_CASE("PoolAllocator allocates, frees, reuses slots and respects alignment", "[core][PoolAllocator]")
{
    PoolAllocator pool{ sizeof(AlignedBlock), alignof(AlignedBlock), 4 };
    CHECK(pool.capacity() == 4);
    CHECK(pool.empty());
    CHECK_FALSE(pool.full());

    std::vector<void*> blocks;
    for (int i = 0; i < 4; ++i)
    {
        void* ptr = pool.allocate();
        REQUIRE(ptr != nullptr);
        CHECK(pool.owns(ptr));
        CHECK((reinterpret_cast<std::uintptr_t>(ptr) % 64u) == 0u);
        blocks.push_back(ptr);
    }

    CHECK(pool.full());
    CHECK(pool.allocate() == nullptr);

    // Free middle slot and verify immediate reuse
    void* freedSlot = blocks[1];
    pool.deallocate(freedSlot);
    CHECK(pool.usedCount() == 3);
    CHECK(pool.freeCount() == 1);

    void* reused = pool.allocate();
    CHECK(reused == freedSlot);
    CHECK(pool.full());

    // Free all blocks
    for (void* ptr : blocks)
    {
        pool.deallocate(ptr);
    }
    pool.deallocate(nullptr);
    CHECK(pool.empty());
}

TEST_CASE("ObjectPool constructs and destroys non-copyable objects cleanly", "[core][PoolAllocator]")
{
    TrackedObject::alive = 0;

    {
        ObjectPool<TrackedObject> pool{ 3 };
        TrackedObject* a = pool.create(1);
        TrackedObject* b = pool.create(2);
        TrackedObject* c = pool.create(3);
        REQUIRE(a != nullptr);
        REQUIRE(b != nullptr);
        REQUIRE(c != nullptr);
        CHECK(pool.create(4) == nullptr);
        CHECK(TrackedObject::alive == 3);
        CHECK(*b->owned == 20);

        pool.destroy(b);
        CHECK(TrackedObject::alive == 2);

        TrackedObject* d = pool.create(4);
        REQUIRE(d != nullptr);
        CHECK(d == b);
        CHECK(*d->owned == 40);

        pool.destroy(a);
        pool.destroy(c);
        pool.destroy(d);
        pool.destroy(nullptr);
        CHECK(pool.empty());
        CHECK(TrackedObject::alive == 0);
    }

    CHECK(TrackedObject::alive == 0);
}
