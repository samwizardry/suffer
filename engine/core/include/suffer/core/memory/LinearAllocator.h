#pragma once

// std
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <new>
#include <span>
#include <type_traits>
#include <utility>

// deps
#include <suffer/core/Core.h>
#include <suffer/core/Assert.h>

namespace suffer::core {

class LinearAllocator
{
private:
    static constexpr std::size_t BaseAlignment = 64;

    std::byte* m_base{ nullptr };
    std::size_t m_capacity{ 0 };
    std::size_t m_offset{ 0 };
    std::size_t m_peakOffset{ 0 };

    void release() noexcept
    {
        if (m_base != nullptr)
        {
            ::operator delete(m_base, std::align_val_t{ BaseAlignment });
            m_base = nullptr;
        }
        m_capacity = 0;
        m_offset = 0;
        m_peakOffset = 0;
    }

public:
    struct Marker
    {
        std::size_t offset{ 0 };
    };

    explicit LinearAllocator(std::size_t capacityBytes)
        : m_capacity{ capacityBytes }
    {
        SUFFER_ASSERT(capacityBytes > 0);
        if (capacityBytes > 0)
        {
            m_base = static_cast<std::byte*>(::operator new(capacityBytes, std::align_val_t{ BaseAlignment }));
        }
    }

    ~LinearAllocator() noexcept
    {
        release();
    }

    LinearAllocator(const LinearAllocator&) = delete;
    LinearAllocator& operator=(const LinearAllocator&) = delete;

    LinearAllocator(LinearAllocator&& other) noexcept
        : m_base{ std::exchange(other.m_base, nullptr) }
        , m_capacity{ std::exchange(other.m_capacity, 0) }
        , m_offset{ std::exchange(other.m_offset, 0) }
        , m_peakOffset{ std::exchange(other.m_peakOffset, 0) }
    {
    }

    LinearAllocator& operator=(LinearAllocator&& other) noexcept
    {
        if (this != &other)
        {
            release();
            m_base = std::exchange(other.m_base, nullptr);
            m_capacity = std::exchange(other.m_capacity, 0);
            m_offset = std::exchange(other.m_offset, 0);
            m_peakOffset = std::exchange(other.m_peakOffset, 0);
        }
        return *this;
    }

    [[nodiscard]] void* allocateBytes(std::size_t sizeBytes, std::size_t alignment = __STDCPP_DEFAULT_NEW_ALIGNMENT__) noexcept
    {
        SUFFER_ASSERT(alignment > 0 && std::has_single_bit(alignment));
        if (m_base == nullptr || alignment == 0 || !std::has_single_bit(alignment))
        {
            return nullptr;
        }

        const auto baseAddr = reinterpret_cast<std::uintptr_t>(m_base);
        const std::uintptr_t currentAddr = baseAddr + m_offset;
        const std::uintptr_t alignedAddr = alignUp(currentAddr, alignment);
        const std::size_t padding = alignedAddr - currentAddr;
        const std::size_t available = m_capacity - m_offset;

        if (padding > available || sizeBytes > available - padding)
        {
            SUFFER_ASSERT(false, "LinearAllocator overflow (requested={} bytes, remaining={} bytes).", sizeBytes, available);
            return nullptr;
        }

        const std::size_t alignedOffset = m_offset + padding;
        m_offset = alignedOffset + sizeBytes;
        m_peakOffset = std::max(m_peakOffset, m_offset);
        return m_base + alignedOffset;
    }

    template <typename T, typename... Args>
    [[nodiscard]] T* allocate(Args&&... args)
    {
        static_assert(std::is_trivially_destructible_v<T>, "LinearAllocator does not run destructors!");
        void* mem = allocateBytes(sizeof(T), alignof(T));
        if (mem == nullptr)
        {
            return nullptr;
        }

        return std::construct_at(static_cast<T*>(mem), std::forward<Args>(args)...);
    }

    template <typename T>
    [[nodiscard]] std::span<T> allocateArray(std::size_t count)
    {
        static_assert(std::is_trivially_destructible_v<T>, "LinearAllocator does not run destructors!");
        static_assert(std::is_default_constructible_v<T>, "allocateArray requires default-constructible T!");

        if (count == 0)
        {
            return {};
        }

        void* mem = allocateBytes(sizeof(T) * count, alignof(T));
        if (mem == nullptr)
        {
            return {};
        }

        auto* elements = static_cast<T*>(mem);
        for (std::size_t i = 0; i < count; ++i)
        {
            std::construct_at(elements + i);
        }

        return { elements, count };
    }

    [[nodiscard]] Marker mark() const noexcept { return Marker{ .offset = m_offset }; }

    void rewind(Marker marker) noexcept
    {
        SUFFER_ASSERT(marker.offset <= m_offset);
        m_offset = marker.offset;
    }

    void reset() noexcept { m_offset = 0; }

    [[nodiscard]] std::size_t capacity() const noexcept { return m_capacity; }
    [[nodiscard]] std::size_t used() const noexcept { return m_offset; }
    [[nodiscard]] std::size_t remaining() const noexcept { return m_capacity - m_offset; }
    [[nodiscard]] std::size_t peakUsage() const noexcept { return m_peakOffset; }
};

class LinearScratchScope
{
private:
    LinearAllocator* m_allocator{ nullptr };
    LinearAllocator::Marker m_marker{};

public:
    explicit LinearScratchScope(LinearAllocator& allocator) noexcept
        : m_allocator{ &allocator }
        , m_marker{ allocator.mark() }
    {
    }

    ~LinearScratchScope() noexcept
    {
        m_allocator->rewind(m_marker);
    }

    LinearScratchScope(const LinearScratchScope&) = delete;
    LinearScratchScope& operator=(const LinearScratchScope&) = delete;
    LinearScratchScope(LinearScratchScope&&) = delete;
    LinearScratchScope& operator=(LinearScratchScope&&) = delete;
};

}
