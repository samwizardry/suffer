#pragma once

// std
#include <atomic>
#include <cstdint>
#include <thread>

#if defined(_M_X64) || defined(_M_IX86) || defined(__x86_64__) || defined(__i386__)
#include <emmintrin.h>
#elif defined(_MSC_VER) && defined(_M_ARM64)
#include <intrin.h>
#endif

namespace suffer::core {

namespace detail {

inline void cpuRelax() noexcept
{
#if defined(_M_X64) || defined(_M_IX86) || defined(__x86_64__) || defined(__i386__)
    _mm_pause();
#elif defined(_MSC_VER) && defined(_M_ARM64)
    __yield();
#elif defined(__aarch64__) || defined(__arm__)
    asm volatile("yield" ::: "memory");
#else
    std::this_thread::yield();
#endif
}

}

class SpinLock
{
private:
    std::atomic_flag m_locked{};

public:
    SpinLock() noexcept = default;
    ~SpinLock() noexcept = default;

    SpinLock(const SpinLock&) = delete;
    SpinLock& operator=(const SpinLock&) = delete;
    SpinLock(SpinLock&&) = delete;
    SpinLock& operator=(SpinLock&&) = delete;

    [[nodiscard]] bool try_lock() noexcept
    {
        return !m_locked.test(std::memory_order_relaxed)
            && !m_locked.test_and_set(std::memory_order_acquire);
    }

    void lock() noexcept
    {
        constexpr std::uint32_t maxSpinCount = 32;

        for (;;)
        {
            if (!m_locked.test_and_set(std::memory_order_acquire))
            {
                return;
            }

            std::uint32_t spins = 0;
            while (m_locked.test(std::memory_order_relaxed))
            {
                if (spins < maxSpinCount)
                {
                    detail::cpuRelax();
                    ++spins;
                }
                else
                {
                    std::this_thread::yield();
                }
            }
        }
    }

    void unlock() noexcept
    {
        m_locked.clear(std::memory_order_release);
    }
};

}
