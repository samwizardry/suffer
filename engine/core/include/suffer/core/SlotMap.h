#pragma once

// std
#include <cstdint>
#include <vector>
#include <utility>
#include <type_traits>

// target
#include "Assert.h"

namespace suffer::core {

struct SlotHandle
{
    static constexpr uint32_t IndexBits = 20;
    static constexpr uint32_t GenerationBits = 12;
    static constexpr uint32_t MaxSlots = (1u << IndexBits) - 1u;

    static_assert(IndexBits + GenerationBits == sizeof(uint32_t) * 8);

    uint32_t index : IndexBits{ 0 };
    uint32_t generation : GenerationBits{ 0 };

    constexpr bool operator==(const SlotHandle&) const noexcept = default;
    [[nodiscard]] constexpr bool isValid() const noexcept { return generation > 0; }
    constexpr explicit operator bool() const noexcept { return isValid(); }
};

template<typename T>
struct TypedSlotHandle
{
};

struct SlotHandle64
{
    uint32_t index{ 0 };
    uint32_t generation{ 0 };

    constexpr bool operator==(const SlotHandle64&) const noexcept = default;
    [[nodiscard]] constexpr bool isValid() const noexcept { return generation > 0; }
    constexpr explicit operator bool() const noexcept { return isValid(); }
};

static_assert(sizeof(SlotHandle) == sizeof(uint32_t));

template<typename T>
class SlotMap
{
private:
    struct Slot
    {
        uint32_t dataIndex : SlotHandle::IndexBits{ 0 };
        uint32_t generation : SlotHandle::GenerationBits{ 1 };
    };

    static_assert(sizeof(Slot) == sizeof(uint32_t));

private:
    static constexpr uint32_t InvalidIndex = SlotHandle::MaxSlots;

    std::vector<Slot> m_slots;
    uint32_t m_freeHead{ InvalidIndex };

    std::vector<T> m_data;
    std::vector<uint32_t> m_erase;

public:
    SlotMap() = default;
    ~SlotMap() = default;

    SlotMap(const SlotMap&) = delete;
    SlotMap& operator=(const SlotMap&) = delete;
    SlotMap(SlotMap&& other) = delete;
    SlotMap& operator=(SlotMap&& other) = delete;

    void reserve(uint32_t capacity)
    {
        m_slots.reserve(capacity);
        m_data.reserve(capacity);
        m_erase.reserve(capacity);
    }

    [[nodiscard]] uint32_t slotCapacity() const noexcept { return static_cast<uint32_t>(m_slots.capacity()); }
    [[nodiscard]] uint32_t slotCount() const noexcept { return static_cast<uint32_t>(m_slots.size()); }
    [[nodiscard]] uint32_t capacity() const noexcept { return static_cast<uint32_t>(m_data.capacity()); }
    [[nodiscard]] uint32_t count() const noexcept { return static_cast<uint32_t>(m_data.size()); }
    [[nodiscard]] bool empty() const noexcept { return m_data.empty(); }

    [[nodiscard]] bool isValid(SlotHandle handle) const noexcept
    {
        return handle.generation > 0
            && handle.index < m_slots.size()
            && m_slots[handle.index].generation == handle.generation;
    }

    template<typename... Args>
    [[nodiscard]] SlotHandle emplaceBack(Args&&... args)
    {
        SUFFER_ASSERT(m_freeHead != InvalidIndex || m_slots.size() < InvalidIndex);
        const auto dataIndex = static_cast<uint32_t>(m_data.size());
        m_data.emplace_back(std::forward<Args>(args)...);

        uint32_t slotIndex{};

        if (m_freeHead != InvalidIndex)
        {
            slotIndex = m_freeHead;
            m_freeHead = m_slots[m_freeHead].dataIndex;
            m_slots[slotIndex].dataIndex = dataIndex;
        }
        else
        {
            slotIndex = static_cast<uint32_t>(m_slots.size());
            m_slots.emplace_back(dataIndex, 1);
        }

        m_erase.emplace_back(slotIndex);

        return SlotHandle{ .index = slotIndex, .generation = m_slots[slotIndex].generation };
    }

    [[nodiscard]] SlotHandle pushBack(const T& value)
    {
        return emplaceBack(value);
    }

    [[nodiscard]] SlotHandle pushBack(T&& value)
    {
        return emplaceBack(std::move(value));
    }

    [[nodiscard]] T& get(SlotHandle handle) noexcept
    {
        SUFFER_ASSERT(isValid(handle));
        return m_data[m_slots[handle.index].dataIndex];
    }

    [[nodiscard]] const T& get(SlotHandle handle) const noexcept
    {
        SUFFER_ASSERT(isValid(handle));
        return m_data[m_slots[handle.index].dataIndex];
    }

    [[nodiscard]] T* tryGet(SlotHandle handle) noexcept
    {
        if (isValid(handle))
        {
            return &m_data[m_slots[handle.index].dataIndex];
        }

        return nullptr;
    }

    [[nodiscard]] const T* tryGet(SlotHandle handle) const noexcept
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
    [[nodiscard]] std::vector<T>::reverse_iterator rbegin() noexcept { return m_data.rbegin(); }
    [[nodiscard]] std::vector<T>::reverse_iterator rend() noexcept { return m_data.rend(); }
    [[nodiscard]] std::vector<T>::const_reverse_iterator rbegin() const noexcept { return m_data.rbegin(); }
    [[nodiscard]] std::vector<T>::const_reverse_iterator rend() const noexcept { return m_data.rend(); }

    bool erase(SlotHandle handle) noexcept(std::is_nothrow_move_assignable_v<T>)
    {
        if (!isValid(handle))
        {
            return false;
        }

        Slot& slotToErase = m_slots[handle.index];

        const uint32_t dataIndex = slotToErase.dataIndex;
        const auto lastDataIndex = static_cast<uint32_t>(m_data.size() - 1);

        if (dataIndex != lastDataIndex)
        {
            const uint32_t movedSlotIndex = m_erase[lastDataIndex];
            m_data[dataIndex] = std::move(m_data[lastDataIndex]);
            m_erase[dataIndex] = movedSlotIndex;
            m_slots[movedSlotIndex].dataIndex = dataIndex;
        }

        m_data.pop_back();
        m_erase.pop_back();

        ++slotToErase.generation;
        if (slotToErase.generation == 0)
        {
            slotToErase.generation = 1;
        }

        slotToErase.dataIndex = m_freeHead;
        m_freeHead = handle.index;

        return true;
    }

    void clear() noexcept
    {
        for (const uint32_t slotIndex : m_erase)
        {
            Slot& slot = m_slots[slotIndex];

            ++slot.generation;
            if (slot.generation == 0)
            {
                slot.generation = 1;
            }

            slot.dataIndex = m_freeHead;
            m_freeHead = slotIndex;
        }

        m_data.clear();
        m_erase.clear();
    }
};

}
