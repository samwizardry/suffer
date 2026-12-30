// Fedor Pikus - "The Speed of Concurrency: Is Lock-Free Faster?" (CppCon 2016)
// Fedor Pikus - "Live Lock-Free or Deadlock" (CppCon 2015)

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
class MpscQueue
{
private:
    static constexpr std::size_t CacheLineSize = 64;
    static_assert(std::atomic<std::size_t>::is_always_lock_free);

    struct Slot
    {
        std::atomic<std::size_t> sequence{ 0 };
        alignas(T) std::byte storage[sizeof(T)];

        [[nodiscard]] T* ptr() noexcept
        {
            return reinterpret_cast<T*>(storage);
        }
    };

    Slot* m_slots{ nullptr };
    std::size_t m_capacity{ 0 };
    std::size_t m_mask{ 0 };

    [[maybe_unused]] std::byte m_pad0[CacheLineSize]{};

    // Shared across producers
    std::atomic<std::size_t> m_tail{ 0 };

    [[maybe_unused]] std::byte m_pad1[CacheLineSize]{};

    // Owned by the single consumer
    std::atomic<std::size_t> m_head{ 0 };

    [[maybe_unused]] std::byte m_pad2[CacheLineSize]{};

public:
    explicit MpscQueue(std::size_t capacity)
        : m_capacity{ capacity }
        , m_mask{ capacity - 1u }
    {
        SUFFER_ASSERT(capacity >= 2u && std::has_single_bit(capacity),
            "MpscQueue capacity must be a power of two >= 2.");

        if (capacity >= 2u && std::has_single_bit(capacity))
        {
            m_slots = static_cast<Slot*>(::operator new(sizeof(Slot) * capacity, std::align_val_t{ alignof(Slot) }));
            for (std::size_t i = 0; i < capacity; ++i)
            {
                Slot* slot = std::construct_at(m_slots + i);
                slot->sequence.store(i, std::memory_order_relaxed);
            }
        }
        else
        {
            m_capacity = 0;
            m_mask = 0;
        }
    }

    ~MpscQueue() noexcept
    {
        if (m_slots != nullptr)
        {
            std::size_t pos = m_head.load(std::memory_order_relaxed);
            for (;;)
            {
                Slot* slot = &m_slots[pos & m_mask];
                const std::size_t seq = slot->sequence.load(std::memory_order_relaxed);
                const auto diff = static_cast<std::ptrdiff_t>(seq - (pos + 1u));
                if (diff < 0)
                {
                    break;
                }

                std::destroy_at(slot->ptr());
                slot->sequence.store(pos + m_capacity, std::memory_order_relaxed);
                ++pos;
            }

            std::destroy_n(m_slots, m_capacity);
            ::operator delete(m_slots, std::align_val_t{ alignof(Slot) });
            m_slots = nullptr;
        }
    }

    MpscQueue(const MpscQueue&) = delete;
    MpscQueue& operator=(const MpscQueue&) = delete;
    MpscQueue(MpscQueue&&) = delete;
    MpscQueue& operator=(MpscQueue&&) = delete;

    template <typename... Args>
    [[nodiscard]] bool tryEmplace(Args&&... args)
    {
        Slot* slot = nullptr;
        std::size_t pos = m_tail.load(std::memory_order_relaxed);

        for (;;)
        {
            slot = &m_slots[pos & m_mask];
            const std::size_t seq = slot->sequence.load(std::memory_order_acquire);
            const auto diff = static_cast<std::ptrdiff_t>(seq - pos);

            if (diff == 0)
            {
                if (m_tail.compare_exchange_weak(pos, pos + 1u, std::memory_order_relaxed))
                {
                    break;
                }
            }
            else if (diff < 0)
            {
                return false;
            }
            else
            {
                pos = m_tail.load(std::memory_order_relaxed);
            }
        }

        std::construct_at(slot->ptr(), std::forward<Args>(args)...);
        slot->sequence.store(pos + 1u, std::memory_order_release);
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
        const std::size_t pos = m_head.load(std::memory_order_relaxed);
        Slot* slot = &m_slots[pos & m_mask];
        const std::size_t seq = slot->sequence.load(std::memory_order_acquire);
        const auto diff = static_cast<std::ptrdiff_t>(seq - (pos + 1u));

        if (diff < 0)
        {
            return false;
        }

        out = std::move(*slot->ptr());
        std::destroy_at(slot->ptr());
        slot->sequence.store(pos + m_capacity, std::memory_order_release);
        m_head.store(pos + 1u, std::memory_order_relaxed);
        return true;
    }

    [[nodiscard]] std::optional<T> tryPop()
    {
        const std::size_t pos = m_head.load(std::memory_order_relaxed);
        Slot* slot = &m_slots[pos & m_mask];
        const std::size_t seq = slot->sequence.load(std::memory_order_acquire);
        const auto diff = static_cast<std::ptrdiff_t>(seq - (pos + 1u));

        if (diff < 0)
        {
            return std::nullopt;
        }

        std::optional<T> result{ std::in_place, std::move(*slot->ptr()) };
        std::destroy_at(slot->ptr());
        slot->sequence.store(pos + m_capacity, std::memory_order_release);
        m_head.store(pos + 1u, std::memory_order_relaxed);
        return result;
    }

    [[nodiscard]] std::size_t capacity() const noexcept { return m_capacity; }

    [[nodiscard]] std::size_t sizeApprox() const noexcept
    {
        const std::size_t tail = m_tail.load(std::memory_order_acquire);
        const std::size_t head = m_head.load(std::memory_order_acquire);
        return tail >= head ? tail - head : 0;
    }

    [[nodiscard]] bool emptyApprox() const noexcept
    {
        return sizeApprox() == 0;
    }
};

}
