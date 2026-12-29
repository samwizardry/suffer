#pragma once

// std
#include <cstdint>
#include <limits>
#include <type_traits>
#include <utility>
#include <vector>

// deps
#include <suffer/core/Assert.h>

namespace suffer::core {

template<typename TTag>
struct SlotHandle
{
    static constexpr std::uint32_t IndexBits = 20;
    static constexpr std::uint32_t GenerationBits = 12;
    static constexpr std::uint32_t MaxSlots = (1u << IndexBits) - 1u;

    static_assert(IndexBits + GenerationBits == sizeof(std::uint32_t) * 8);

    struct Slot
    {
        std::uint32_t dataIndex : IndexBits{ 0 };
        std::uint32_t generation : GenerationBits{ 0 };
    };
    static_assert(sizeof(Slot) == sizeof(std::uint32_t));

    std::uint32_t index : IndexBits{ 0 };
    std::uint32_t generation : GenerationBits{ 0 };

    constexpr bool operator==(const SlotHandle&) const noexcept = default;
    [[nodiscard]] constexpr bool isValid() const noexcept { return generation > 0; }
    constexpr explicit operator bool() const noexcept { return isValid(); }
};

static_assert(sizeof(SlotHandle<void>) == sizeof(std::uint32_t));

template<typename TTag>
struct SlotHandle64
{
    static constexpr std::uint32_t IndexBits = 32;
    static constexpr std::uint32_t GenerationBits = 32;
    static constexpr std::uint32_t MaxSlots = std::numeric_limits<std::uint32_t>::max();

    struct Slot
    {
        std::uint32_t dataIndex{ 0 };
        std::uint32_t generation{ 0 };
    };
    static_assert(sizeof(Slot) == sizeof(std::uint64_t));

    std::uint32_t index{ 0 };
    std::uint32_t generation{ 0 };

    constexpr bool operator==(const SlotHandle64&) const noexcept = default;
    [[nodiscard]] constexpr bool isValid() const noexcept { return generation > 0; }
    constexpr explicit operator bool() const noexcept { return isValid(); }
};

static_assert(sizeof(SlotHandle64<void>) == sizeof(std::uint64_t));

namespace detail {

template<typename T>
struct IsSlotHandle : std::false_type {};

template<typename TTag>
struct IsSlotHandle<SlotHandle<TTag>> : std::true_type {};

template<typename TTag>
struct IsSlotHandle<SlotHandle64<TTag>> : std::true_type {};

} // namespace detail

template<typename T>
concept SlotHandleType = detail::IsSlotHandle<T>::value;

template<SlotHandleType THandle, typename T>
class SlotMap
{
private:
    using Slot = typename THandle::Slot;

    static constexpr std::uint32_t InvalidIndex = THandle::MaxSlots;

    std::vector<Slot> m_slots;
    std::uint32_t m_freeHead{ InvalidIndex };

    std::vector<T> m_data;
    std::vector<std::uint32_t> m_erase;

public:
    SlotMap() = default;
    ~SlotMap() = default;

    SlotMap(const SlotMap&) = delete;
    SlotMap& operator=(const SlotMap&) = delete;
    SlotMap(SlotMap&& other) = delete;
    SlotMap& operator=(SlotMap&& other) = delete;

    void reserve(std::uint32_t capacity)
    {
        m_slots.reserve(capacity);
        m_data.reserve(capacity);
        m_erase.reserve(capacity);
    }

    [[nodiscard]] std::uint32_t slotCapacity() const noexcept { return static_cast<std::uint32_t>(m_slots.capacity()); }
    [[nodiscard]] std::uint32_t slotCount() const noexcept { return static_cast<std::uint32_t>(m_slots.size()); }
    [[nodiscard]] std::uint32_t capacity() const noexcept { return static_cast<std::uint32_t>(m_data.capacity()); }
    [[nodiscard]] std::uint32_t count() const noexcept { return static_cast<std::uint32_t>(m_data.size()); }
    [[nodiscard]] bool empty() const noexcept { return m_data.empty(); }

    [[nodiscard]] bool isValid(THandle handle) const noexcept
    {
        return handle.generation > 0
            && handle.index < m_slots.size()
            && m_slots[handle.index].generation == handle.generation;
    }

    template<typename... Args>
    [[nodiscard]] THandle emplaceBack(Args&&... args)
    {
        SUFFER_ASSERT(m_freeHead != InvalidIndex || m_slots.size() < InvalidIndex);
        const auto dataIndex = static_cast<std::uint32_t>(m_data.size());
        m_data.emplace_back(std::forward<Args>(args)...);

        std::uint32_t slotIndex{};

        if (m_freeHead != InvalidIndex)
        {
            slotIndex = m_freeHead;
            m_freeHead = m_slots[m_freeHead].dataIndex;
            m_slots[slotIndex].dataIndex = dataIndex;
        }
        else
        {
            slotIndex = static_cast<std::uint32_t>(m_slots.size());
            m_slots.push_back(Slot{ .dataIndex = dataIndex, .generation = 1u });
        }

        m_erase.push_back(slotIndex);

        return THandle{ .index = slotIndex, .generation = m_slots[slotIndex].generation };
    }

    [[nodiscard]] THandle pushBack(const T& value)
    {
        return emplaceBack(value);
    }

    [[nodiscard]] THandle pushBack(T&& value)
    {
        return emplaceBack(std::move(value));
    }

    [[nodiscard]] T& get(THandle handle) noexcept
    {
        SUFFER_ASSERT(isValid(handle));
        return m_data[m_slots[handle.index].dataIndex];
    }

    [[nodiscard]] const T& get(THandle handle) const noexcept
    {
        SUFFER_ASSERT(isValid(handle));
        return m_data[m_slots[handle.index].dataIndex];
    }

    [[nodiscard]] T* tryGet(THandle handle) noexcept
    {
        if (isValid(handle))
        {
            return &m_data[m_slots[handle.index].dataIndex];
        }

        return nullptr;
    }

    [[nodiscard]] const T* tryGet(THandle handle) const noexcept
    {
        if (isValid(handle))
        {
            return &m_data[m_slots[handle.index].dataIndex];
        }

        return nullptr;
    }

    [[nodiscard]] std::vector<T>::iterator begin() noexcept { return m_data.begin(); }
    [[nodiscard]] std::vector<T>::iterator end() noexcept { return m_data.end(); }
    [[nodiscard]] std::vector<T>::const_iterator begin() const noexcept { return m_data.begin(); }
    [[nodiscard]] std::vector<T>::const_iterator end() const noexcept { return m_data.end(); }
    [[nodiscard]] std::vector<T>::const_iterator cbegin() const noexcept { return m_data.cbegin(); }
    [[nodiscard]] std::vector<T>::const_iterator cend() const noexcept { return m_data.cend(); }
    [[nodiscard]] std::vector<T>::reverse_iterator rbegin() noexcept { return m_data.rbegin(); }
    [[nodiscard]] std::vector<T>::reverse_iterator rend() noexcept { return m_data.rend(); }
    [[nodiscard]] std::vector<T>::const_reverse_iterator rbegin() const noexcept { return m_data.rbegin(); }
    [[nodiscard]] std::vector<T>::const_reverse_iterator rend() const noexcept { return m_data.rend(); }
    [[nodiscard]] std::vector<T>::const_reverse_iterator crbegin() const noexcept { return m_data.crbegin(); }
    [[nodiscard]] std::vector<T>::const_reverse_iterator crend() const noexcept { return m_data.crend(); }

    bool erase(THandle handle) noexcept(std::is_nothrow_move_assignable_v<T>)
    {
        if (!isValid(handle))
        {
            return false;
        }

        Slot& slotToErase = m_slots[handle.index];

        const std::uint32_t dataIndex = slotToErase.dataIndex;
        const auto lastDataIndex = static_cast<std::uint32_t>(m_data.size() - 1u);

        if (dataIndex != lastDataIndex)
        {
            const std::uint32_t movedSlotIndex = m_erase[lastDataIndex];
            m_data[dataIndex] = std::move(m_data[lastDataIndex]);
            m_erase[dataIndex] = movedSlotIndex;
            m_slots[movedSlotIndex].dataIndex = dataIndex;
        }

        m_data.pop_back();
        m_erase.pop_back();

        ++slotToErase.generation;
        if (slotToErase.generation == 0)
        {
            slotToErase.generation = 1u;
        }

        slotToErase.dataIndex = m_freeHead;
        m_freeHead = handle.index;

        return true;
    }

    void clear() noexcept
    {
        for (const std::uint32_t slotIndex : m_erase)
        {
            Slot& slot = m_slots[slotIndex];

            ++slot.generation;
            if (slot.generation == 0)
            {
                slot.generation = 1u;
            }

            slot.dataIndex = m_freeHead;
            m_freeHead = slotIndex;
        }

        m_data.clear();
        m_erase.clear();
    }
};

}
