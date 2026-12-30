#pragma once

// std
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <utility>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Assert.h>

namespace suffer::core {

class PoolAllocator
{
private:
    struct FreeNode
    {
        FreeNode* next{ nullptr };
    };

    std::byte* m_memory{ nullptr };
    FreeNode* m_freeHead{ nullptr };
    std::size_t m_stride{ 0 };
    std::size_t m_alignment{ 0 };
    std::size_t m_capacity{ 0 };
    std::size_t m_usedCount{ 0 };

    void buildFreeList() noexcept
    {
        m_freeHead = nullptr;
        m_usedCount = 0;

        if (m_memory == nullptr || m_capacity == 0)
        {
            return;
        }

        // Build in reverse so initial allocations come out in ascending memory order
        for (std::size_t i = m_capacity; i > 0; --i)
        {
            auto* node = std::construct_at(reinterpret_cast<FreeNode*>(m_memory + (i - 1u) * m_stride));
            node->next = m_freeHead;
            m_freeHead = node;
        }
    }

    void release() noexcept
    {
        SUFFER_ASSERT(m_usedCount == 0, "PoolAllocator destroyed with {} unfreed blocks!", m_usedCount);

        if (m_memory != nullptr)
        {
            ::operator delete(m_memory, std::align_val_t{ m_alignment });
            m_memory = nullptr;
        }

        m_freeHead = nullptr;
        m_stride = 0;
        m_alignment = 0;
        m_capacity = 0;
        m_usedCount = 0;
    }

public:
    PoolAllocator(std::size_t blockSize, std::size_t blockAlignment, std::size_t blockCount)
    {
        SUFFER_ASSERT(blockCount > 0);
        SUFFER_ASSERT(blockAlignment > 0 && std::has_single_bit(blockAlignment));

        if (blockCount == 0 || blockAlignment == 0 || !std::has_single_bit(blockAlignment))
        {
            return;
        }

        m_alignment = std::max(blockAlignment, alignof(FreeNode));
        m_stride = alignUp(std::max(blockSize, sizeof(FreeNode)), m_alignment);
        m_capacity = blockCount;
        m_memory = static_cast<std::byte*>(::operator new(m_stride * m_capacity, std::align_val_t{ m_alignment }));

        buildFreeList();
    }

    ~PoolAllocator() noexcept
    {
        release();
    }

    PoolAllocator(const PoolAllocator&) = delete;
    PoolAllocator& operator=(const PoolAllocator&) = delete;

    PoolAllocator(PoolAllocator&& other) noexcept
        : m_memory{ std::exchange(other.m_memory, nullptr) }
        , m_freeHead{ std::exchange(other.m_freeHead, nullptr) }
        , m_stride{ std::exchange(other.m_stride, 0) }
        , m_alignment{ std::exchange(other.m_alignment, 0) }
        , m_capacity{ std::exchange(other.m_capacity, 0) }
        , m_usedCount{ std::exchange(other.m_usedCount, 0) }
    {
    }

    PoolAllocator& operator=(PoolAllocator&& other) noexcept
    {
        if (this != &other)
        {
            release();
            m_memory = std::exchange(other.m_memory, nullptr);
            m_freeHead = std::exchange(other.m_freeHead, nullptr);
            m_stride = std::exchange(other.m_stride, 0);
            m_alignment = std::exchange(other.m_alignment, 0);
            m_capacity = std::exchange(other.m_capacity, 0);
            m_usedCount = std::exchange(other.m_usedCount, 0);
        }
        return *this;
    }

    [[nodiscard]] void* allocate() noexcept
    {
        if (m_freeHead == nullptr)
        {
            return nullptr;
        }

        FreeNode* node = m_freeHead;
        m_freeHead = node->next;
        ++m_usedCount;
        return node;
    }

    void deallocate(void* ptr) noexcept
    {
        if (ptr == nullptr)
        {
            return;
        }

        SUFFER_ASSERT(owns(ptr), "Pointer does not belong to this PoolAllocator!");
        SUFFER_ASSERT(m_usedCount > 0);

        const auto baseAddr = reinterpret_cast<std::uintptr_t>(m_memory);
        const auto ptrAddr = reinterpret_cast<std::uintptr_t>(ptr);
        SUFFER_ASSERT((ptrAddr - baseAddr) % m_stride == 0, "Misaligned pointer passed to PoolAllocator::deallocate!");

        auto* node = std::construct_at(static_cast<FreeNode*>(ptr));
        node->next = m_freeHead;
        m_freeHead = node;
        --m_usedCount;
    }

    void reset() noexcept
    {
        buildFreeList();
    }

    [[nodiscard]] bool owns(const void* ptr) const noexcept
    {
        if (m_memory == nullptr || ptr == nullptr)
        {
            return false;
        }

        const auto baseAddr = reinterpret_cast<std::uintptr_t>(m_memory);
        const auto endAddr = baseAddr + m_stride * m_capacity;
        const auto ptrAddr = reinterpret_cast<std::uintptr_t>(ptr);
        return ptrAddr >= baseAddr && ptrAddr < endAddr;
    }

    [[nodiscard]] std::size_t blockStride() const noexcept { return m_stride; }
    [[nodiscard]] std::size_t capacity() const noexcept { return m_capacity; }
    [[nodiscard]] std::size_t usedCount() const noexcept { return m_usedCount; }
    [[nodiscard]] std::size_t freeCount() const noexcept { return m_capacity - m_usedCount; }
    [[nodiscard]] bool empty() const noexcept { return m_usedCount == 0; }
    [[nodiscard]] bool full() const noexcept { return m_usedCount == m_capacity; }
};

template <typename T>
class ObjectPool
{
private:
    PoolAllocator m_pool;

public:
    explicit ObjectPool(std::size_t capacity)
        : m_pool{ sizeof(T), alignof(T), capacity }
    {
    }

    ~ObjectPool() noexcept = default;

    ObjectPool(const ObjectPool&) = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;
    ObjectPool(ObjectPool&&) noexcept = default;
    ObjectPool& operator=(ObjectPool&&) noexcept = default;

    template <typename... Args>
    [[nodiscard]] T* create(Args&&... args)
    {
        void* mem = m_pool.allocate();
        if (mem == nullptr)
        {
            return nullptr;
        }

        return std::construct_at(static_cast<T*>(mem), std::forward<Args>(args)...);
    }

    void destroy(T* ptr) noexcept
    {
        if (ptr == nullptr)
        {
            return;
        }

        std::destroy_at(ptr);
        m_pool.deallocate(ptr);
    }

    [[nodiscard]] bool owns(const T* ptr) const noexcept { return m_pool.owns(ptr); }
    [[nodiscard]] std::size_t capacity() const noexcept { return m_pool.capacity(); }
    [[nodiscard]] std::size_t usedCount() const noexcept { return m_pool.usedCount(); }
    [[nodiscard]] std::size_t freeCount() const noexcept { return m_pool.freeCount(); }
    [[nodiscard]] bool empty() const noexcept { return m_pool.empty(); }
    [[nodiscard]] bool full() const noexcept { return m_pool.full(); }
};

}
