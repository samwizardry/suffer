#pragma once

// std
#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <span>
#include <type_traits>
#include <utility>
#include <vector>

// deps
#include <suffer/core/Assert.h>

namespace suffer::core {

template <typename TTag>
class SlotHandle
{
public:
    static constexpr std::uint32_t IndexBits = 20;
    static constexpr std::uint32_t GenerationBits = 12;
    static constexpr std::uint32_t IndexMask = (1u << IndexBits) - 1u;
    static constexpr std::uint32_t GenerationMask = (1u << GenerationBits) - 1u;
    static constexpr std::uint32_t MaxSlots = IndexMask;

private:
    std::uint32_t m_bits{ 0 };

public:
    constexpr SlotHandle() noexcept = default;

    constexpr SlotHandle(std::uint32_t index, std::uint32_t generation) noexcept
        : m_bits{ ((generation & GenerationMask) << IndexBits) | (index & IndexMask) }
    {
    }

    [[nodiscard]] static constexpr SlotHandle fromRaw(std::uint32_t raw) noexcept
    {
        SlotHandle h{};
        h.m_bits = raw;
        return h;
    }

    [[nodiscard]] constexpr std::uint32_t index() const noexcept { return m_bits & IndexMask; }
    [[nodiscard]] constexpr std::uint32_t generation() const noexcept { return (m_bits >> IndexBits) & GenerationMask; }
    [[nodiscard]] constexpr std::uint32_t raw() const noexcept { return m_bits; }

    [[nodiscard]] constexpr bool isValid() const noexcept { return generation() != 0u; }
    [[nodiscard]] constexpr explicit operator bool() const noexcept { return isValid(); }

    [[nodiscard]] constexpr bool operator==(const SlotHandle&) const noexcept = default;
    [[nodiscard]] constexpr auto operator<=>(const SlotHandle&) const noexcept = default;
};

static_assert(sizeof(SlotHandle<void>) == sizeof(std::uint32_t));

template <typename TTag>
class SlotHandle64
{
public:
    static constexpr std::uint32_t IndexBits = 32;
    static constexpr std::uint32_t GenerationBits = 32;
    static constexpr std::uint32_t MaxSlots = std::numeric_limits<std::uint32_t>::max();

private:
    std::uint64_t m_bits{ 0 };

public:
    constexpr SlotHandle64() noexcept = default;

    constexpr SlotHandle64(std::uint32_t index, std::uint32_t generation) noexcept
        : m_bits{ (static_cast<std::uint64_t>(generation) << 32u) | static_cast<std::uint64_t>(index) }
    {
    }

    [[nodiscard]] static constexpr SlotHandle64 fromRaw(std::uint64_t raw) noexcept
    {
        SlotHandle64 h{};
        h.m_bits = raw;
        return h;
    }

    [[nodiscard]] constexpr std::uint32_t index() const noexcept { return static_cast<std::uint32_t>(m_bits); }
    [[nodiscard]] constexpr std::uint32_t generation() const noexcept { return static_cast<std::uint32_t>(m_bits >> 32u); }
    [[nodiscard]] constexpr std::uint64_t raw() const noexcept { return m_bits; }

    [[nodiscard]] constexpr bool isValid() const noexcept { return generation() != 0u; }
    [[nodiscard]] constexpr explicit operator bool() const noexcept { return isValid(); }

    [[nodiscard]] constexpr bool operator==(const SlotHandle64&) const noexcept = default;
    [[nodiscard]] constexpr auto operator<=>(const SlotHandle64&) const noexcept = default;
};

static_assert(sizeof(SlotHandle64<void>) == sizeof(std::uint64_t));

namespace detail {

template <typename T>
struct IsSlotHandle : std::false_type {};

template <typename TTag>
struct IsSlotHandle<SlotHandle<TTag>> : std::true_type {};

template <typename TTag>
struct IsSlotHandle<SlotHandle64<TTag>> : std::true_type {};

template <typename THandle>
struct SlotStorage;

template <typename TTag>
struct SlotStorage<SlotHandle<TTag>>
{
    std::uint32_t valueOrNext : SlotHandle<TTag>::IndexBits{ 0 };
    std::uint32_t generation : SlotHandle<TTag>::GenerationBits{ 0 };
};

template <typename TTag>
struct SlotStorage<SlotHandle64<TTag>>
{
    std::uint32_t valueOrNext{ 0 };
    std::uint32_t generation{ 0 };
};

}

template <typename T>
concept SlotHandleType = detail::IsSlotHandle<T>::value;

template <SlotHandleType THandle, typename T>
class SlotMap
{
private:
    using Slot = detail::SlotStorage<THandle>;

    static constexpr std::uint32_t InvalidIndex = THandle::MaxSlots;

    std::vector<Slot> m_slots;
    std::vector<T> m_denseData;
    std::vector<std::uint32_t> m_denseToSlot;
    std::uint32_t m_freeHead{ InvalidIndex };

    static void bumpGeneration(Slot& slot) noexcept
    {
        ++slot.generation;
        if (slot.generation == 0u)
        {
            slot.generation = 1u;
        }
    }

public:
    using value_type = T;
    using handle_type = THandle;
    using iterator = typename std::vector<T>::iterator;
    using const_iterator = typename std::vector<T>::const_iterator;

    SlotMap() = default;
    ~SlotMap() = default;

    SlotMap(const SlotMap&) = delete;
    SlotMap& operator=(const SlotMap&) = delete;

    SlotMap(SlotMap&& other) noexcept
        : m_slots{ std::move(other.m_slots) }
        , m_denseData{ std::move(other.m_denseData) }
        , m_denseToSlot{ std::move(other.m_denseToSlot) }
        , m_freeHead{ std::exchange(other.m_freeHead, InvalidIndex) }
    {
    }

    SlotMap& operator=(SlotMap&& other) noexcept
    {
        if (this != &other)
        {
            m_slots = std::move(other.m_slots);
            m_denseData = std::move(other.m_denseData);
            m_denseToSlot = std::move(other.m_denseToSlot);
            m_freeHead = std::exchange(other.m_freeHead, InvalidIndex);
        }
        return *this;
    }

    void reserve(std::uint32_t newCapacity)
    {
        m_slots.reserve(newCapacity);
        m_denseData.reserve(newCapacity);
        m_denseToSlot.reserve(newCapacity);
    }

    [[nodiscard]] std::uint32_t size() const noexcept { return static_cast<std::uint32_t>(m_denseData.size()); }
    [[nodiscard]] std::uint32_t capacity() const noexcept { return static_cast<std::uint32_t>(m_denseData.capacity()); }
    [[nodiscard]] std::uint32_t slotCount() const noexcept { return static_cast<std::uint32_t>(m_slots.size()); }
    [[nodiscard]] bool empty() const noexcept { return m_denseData.empty(); }

    [[nodiscard]] bool isValid(THandle handle) const noexcept
    {
        const std::uint32_t idx = handle.index();
        return handle.isValid()
            && idx < m_slots.size()
            && m_slots[idx].generation == handle.generation();
    }

    template <typename... Args>
    [[nodiscard]] THandle emplace(Args&&... args)
    {
        SUFFER_ASSERT(m_freeHead != InvalidIndex || m_slots.size() < InvalidIndex);

        const auto denseIndex = static_cast<std::uint32_t>(m_denseData.size());
        m_denseData.emplace_back(std::forward<Args>(args)...);

        std::uint32_t slotIndex = 0;
        if (m_freeHead != InvalidIndex)
        {
            slotIndex = m_freeHead;
            m_freeHead = m_slots[slotIndex].valueOrNext;
            m_slots[slotIndex].valueOrNext = denseIndex;
        }
        else
        {
            slotIndex = static_cast<std::uint32_t>(m_slots.size());
            m_slots.push_back(Slot{ .valueOrNext = denseIndex, .generation = 1u });
        }

        m_denseToSlot.push_back(slotIndex);
        return THandle{ slotIndex, m_slots[slotIndex].generation };
    }

    [[nodiscard]] THandle insert(const T& value) { return emplace(value); }
    [[nodiscard]] THandle insert(T&& value) { return emplace(std::move(value)); }

    [[nodiscard]] T& get(THandle handle) noexcept
    {
        SUFFER_ASSERT(isValid(handle));
        return m_denseData[m_slots[handle.index()].valueOrNext];
    }

    [[nodiscard]] const T& get(THandle handle) const noexcept
    {
        SUFFER_ASSERT(isValid(handle));
        return m_denseData[m_slots[handle.index()].valueOrNext];
    }

    [[nodiscard]] T* tryGet(THandle handle) noexcept
    {
        return isValid(handle) ? &m_denseData[m_slots[handle.index()].valueOrNext] : nullptr;
    }

    [[nodiscard]] const T* tryGet(THandle handle) const noexcept
    {
        return isValid(handle) ? &m_denseData[m_slots[handle.index()].valueOrNext] : nullptr;
    }

    bool erase(THandle handle) noexcept(std::is_nothrow_move_assignable_v<T>)
    {
        if (!isValid(handle))
        {
            return false;
        }

        const std::uint32_t slotIndex = handle.index();
        Slot& slot = m_slots[slotIndex];

        const std::uint32_t denseIndex = slot.valueOrNext;
        const auto lastDenseIndex = static_cast<std::uint32_t>(m_denseData.size() - 1u);

        if (denseIndex != lastDenseIndex)
        {
            const std::uint32_t movedSlotIndex = m_denseToSlot[lastDenseIndex];
            m_denseData[denseIndex] = std::move(m_denseData[lastDenseIndex]);
            m_denseToSlot[denseIndex] = movedSlotIndex;
            m_slots[movedSlotIndex].valueOrNext = denseIndex;
        }

        m_denseData.pop_back();
        m_denseToSlot.pop_back();

        bumpGeneration(slot);
        slot.valueOrNext = m_freeHead;
        m_freeHead = slotIndex;
        return true;
    }

    void clear() noexcept
    {
        for (const std::uint32_t slotIndex : m_denseToSlot)
        {
            Slot& slot = m_slots[slotIndex];
            bumpGeneration(slot);
            slot.valueOrNext = m_freeHead;
            m_freeHead = slotIndex;
        }

        m_denseData.clear();
        m_denseToSlot.clear();
    }

    [[nodiscard]] std::span<T> values() noexcept { return m_denseData; }
    [[nodiscard]] std::span<const T> values() const noexcept { return m_denseData; }

    [[nodiscard]] iterator begin() noexcept { return m_denseData.begin(); }
    [[nodiscard]] iterator end() noexcept { return m_denseData.end(); }
    [[nodiscard]] const_iterator begin() const noexcept { return m_denseData.begin(); }
    [[nodiscard]] const_iterator end() const noexcept { return m_denseData.end(); }
    [[nodiscard]] const_iterator cbegin() const noexcept { return m_denseData.cbegin(); }
    [[nodiscard]] const_iterator cend() const noexcept { return m_denseData.cend(); }
};

}

template <typename TTag>
struct std::hash<suffer::core::SlotHandle<TTag>> // NOLINT(bugprone-std-namespace-modification)
{
    [[nodiscard]] std::size_t operator()(suffer::core::SlotHandle<TTag> h) const noexcept
    {
        return static_cast<std::size_t>(h.raw());
    }
};

template <typename TTag>
struct std::hash<suffer::core::SlotHandle64<TTag>> // NOLINT(bugprone-std-namespace-modification)
{
    [[nodiscard]] std::size_t operator()(suffer::core::SlotHandle64<TTag> h) const noexcept
    {
        return static_cast<std::size_t>(h.raw());
    }
};
