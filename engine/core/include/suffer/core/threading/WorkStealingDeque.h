#pragma once

// std
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>

// deps
#include <suffer/core/Assert.h>

namespace suffer::core {

template <typename T>
class WorkStealingDeque
{
private:
    static constexpr std::size_t CacheLineSize = 64;
    static_assert(std::atomic<std::int64_t>::is_always_lock_free);
    static_assert(std::atomic<T*>::is_always_lock_free);

    std::unique_ptr<std::atomic<T*>[]> m_buffer;
    std::size_t m_capacity{ 0 };
    std::size_t m_mask{ 0 };

    [[maybe_unused]] std::byte m_pad0[CacheLineSize]{};

    // Contended by thieves (stealTop) and owner on the last element (popBottom)
    std::atomic<std::int64_t> m_top{ 0 };

    [[maybe_unused]] std::byte m_pad1[CacheLineSize]{};

    // Written exclusively by the owner thread
    std::atomic<std::int64_t> m_bottom{ 0 };

    [[maybe_unused]] std::byte m_pad2[CacheLineSize]{};

public:
    explicit WorkStealingDeque(std::size_t capacity = 1024)
        : m_capacity{ capacity }
        , m_mask{ capacity - 1u }
    {
        SUFFER_ASSERT(capacity >= 2u && std::has_single_bit(capacity),
            "WorkStealingDeque capacity must be a power of two >= 2.");

        if (capacity >= 2u && std::has_single_bit(capacity))
        {
            m_buffer = std::make_unique<std::atomic<T*>[]>(capacity);
        }
        else
        {
            m_capacity = 0;
            m_mask = 0;
        }
    }

    ~WorkStealingDeque() noexcept = default;

    WorkStealingDeque(const WorkStealingDeque&) = delete;
    WorkStealingDeque& operator=(const WorkStealingDeque&) = delete;
    WorkStealingDeque(WorkStealingDeque&&) = delete;
    WorkStealingDeque& operator=(WorkStealingDeque&&) = delete;

    // Owner thread only (LIFO push)
    [[nodiscard]] bool pushBottom(T* item) noexcept
    {
        SUFFER_ASSERT(item != nullptr);

        const std::int64_t b = m_bottom.load(std::memory_order_relaxed);
        const std::int64_t t = m_top.load(std::memory_order_acquire);

        if (b - t >= static_cast<std::int64_t>(m_capacity))
        {
            return false;
        }

        m_buffer[static_cast<std::size_t>(b) & m_mask].store(item, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_release);
        m_bottom.store(b + 1, std::memory_order_relaxed);
        return true;
    }

    // Owner thread only (LIFO pop)
    [[nodiscard]] T* popBottom() noexcept
    {
        const std::int64_t b = m_bottom.load(std::memory_order_relaxed) - 1;
        m_bottom.store(b, std::memory_order_relaxed);
        std::atomic_thread_fence(std::memory_order_seq_cst);
        std::int64_t t = m_top.load(std::memory_order_relaxed);

        if (t <= b)
        {
            T* item = m_buffer[static_cast<std::size_t>(b) & m_mask].load(std::memory_order_relaxed);
            if (t == b)
            {
                // Last element: race with stealTop() on m_top
                if (!m_top.compare_exchange_strong(t, t + 1, std::memory_order_seq_cst, std::memory_order_relaxed))
                {
                    item = nullptr;
                }
                m_bottom.store(b + 1, std::memory_order_relaxed);
            }
            return item;
        }

        // Deque was empty: restore bottom
        m_bottom.store(b + 1, std::memory_order_relaxed);
        return nullptr;
    }

    // Any thief thread (FIFO steal)
    [[nodiscard]] T* stealTop() noexcept
    {
        std::int64_t t = m_top.load(std::memory_order_acquire);
        std::atomic_thread_fence(std::memory_order_seq_cst);
        const std::int64_t b = m_bottom.load(std::memory_order_acquire);

        if (t < b)
        {
            T* item = m_buffer[static_cast<std::size_t>(t) & m_mask].load(std::memory_order_relaxed);
            if (!m_top.compare_exchange_strong(t, t + 1, std::memory_order_seq_cst, std::memory_order_relaxed))
            {
                return nullptr;
            }
            return item;
        }

        return nullptr;
    }

    [[nodiscard]] std::size_t capacity() const noexcept { return m_capacity; }

    [[nodiscard]] std::size_t sizeApprox() const noexcept
    {
        const std::int64_t b = m_bottom.load(std::memory_order_relaxed);
        const std::int64_t t = m_top.load(std::memory_order_relaxed);
        return b > t ? static_cast<std::size_t>(b - t) : 0u;
    }

    [[nodiscard]] bool emptyApprox() const noexcept
    {
        return sizeApprox() == 0u;
    }
};

}
