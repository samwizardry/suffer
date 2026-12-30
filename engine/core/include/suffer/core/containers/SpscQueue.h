// Charles Frasch - "Single Producer Single Consumer Lock-free FIFO From the Ground Up" (CppCon 2023)
// Fedor Pikus - "C++ Atomics: From Basic to Advanced. What Do They Really Do?" (CppCon 2017)

#pragma once

// std
#include <atomic>
#include <bit>
#include <cstddef>
#include <memory>
#include <new>
#include <optional>
#include <utility>

// deps
#include <suffer/core/Assert.h>

namespace suffer::core {

template <typename T>
class SpscQueue
{
private:
    static constexpr std::size_t CacheLineSize = 64;
    static_assert(std::atomic<std::size_t>::is_always_lock_free);

    T* m_buffer{ nullptr };
    std::size_t m_capacity{ 0 };
    std::size_t m_mask{ 0 };

    [[maybe_unused]] std::byte m_pad0[CacheLineSize]{};

    // Producer-owned cache line
    std::atomic<std::size_t> m_tail{ 0 };
    std::size_t m_cachedHead{ 0 };

    [[maybe_unused]] std::byte m_pad1[CacheLineSize]{};

    // Consumer-owned cache line
    std::atomic<std::size_t> m_head{ 0 };
    std::size_t m_cachedTail{ 0 };

    [[maybe_unused]] std::byte m_pad2[CacheLineSize]{};

public:
    explicit SpscQueue(std::size_t capacity)
        : m_capacity{ capacity }
        , m_mask{ capacity - 1u }
    {
        SUFFER_ASSERT(capacity >= 2u && std::has_single_bit(capacity),
            "SpscQueue capacity must be a power of two >= 2.");

        if (capacity >= 2u && std::has_single_bit(capacity))
        {
            m_buffer = static_cast<T*>(::operator new(sizeof(T) * capacity, std::align_val_t{ alignof(T) }));
        }
        else
        {
            m_capacity = 0;
            m_mask = 0;
        }
    }

    ~SpscQueue() noexcept
    {
        if (m_buffer != nullptr)
        {
            std::size_t head = m_head.load(std::memory_order_relaxed);
            const std::size_t tail = m_tail.load(std::memory_order_relaxed);
            while (head != tail)
            {
                std::destroy_at(m_buffer + (head & m_mask));
                ++head;
            }

            ::operator delete(m_buffer, std::align_val_t{ alignof(T) });
            m_buffer = nullptr;
        }
    }

    SpscQueue(const SpscQueue&) = delete;
    SpscQueue& operator=(const SpscQueue&) = delete;
    SpscQueue(SpscQueue&&) = delete;
    SpscQueue& operator=(SpscQueue&&) = delete;

    template <typename... Args>
    [[nodiscard]] bool tryEmplace(Args&&... args)
    {
        const std::size_t tail = m_tail.load(std::memory_order_relaxed);
        if (tail - m_cachedHead >= m_capacity)
        {
            m_cachedHead = m_head.load(std::memory_order_acquire);
            if (tail - m_cachedHead >= m_capacity)
            {
                return false;
            }
        }

        std::construct_at(m_buffer + (tail & m_mask), std::forward<Args>(args)...);
        m_tail.store(tail + 1u, std::memory_order_release);
        return true;
    }

    [[nodiscard]] bool tryPush(const T& value)
    {
        return tryEmplace(value);
    }

    [[nodiscard]] bool tryPush(T&& value)
    {
        return tryEmplace(std::move(value));
    }

    [[nodiscard]] bool tryPop(T& out)
    {
        const std::size_t head = m_head.load(std::memory_order_relaxed);
        if (head == m_cachedTail)
        {
            m_cachedTail = m_tail.load(std::memory_order_acquire);
            if (head == m_cachedTail)
            {
                return false;
            }
        }

        T* slot = m_buffer + (head & m_mask);
        out = std::move(*slot);
        std::destroy_at(slot);
        m_head.store(head + 1u, std::memory_order_release);
        return true;
    }

    [[nodiscard]] std::optional<T> tryPop()
    {
        const std::size_t head = m_head.load(std::memory_order_relaxed);
        if (head == m_cachedTail)
        {
            m_cachedTail = m_tail.load(std::memory_order_acquire);
            if (head == m_cachedTail)
            {
                return std::nullopt;
            }
        }

        T* slot = m_buffer + (head & m_mask);
        std::optional<T> result{ std::in_place, std::move(*slot) };
        std::destroy_at(slot);
        m_head.store(head + 1u, std::memory_order_release);
        return result;
    }

    [[nodiscard]] std::size_t capacity() const noexcept { return m_capacity; }

    [[nodiscard]] std::size_t sizeApprox() const noexcept
    {
        const std::size_t tail = m_tail.load(std::memory_order_acquire);
        const std::size_t head = m_head.load(std::memory_order_acquire);
        return tail - head;
    }

    [[nodiscard]] bool emptyApprox() const noexcept
    {
        return sizeApprox() == 0;
    }
};

}
