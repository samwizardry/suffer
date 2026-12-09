#pragma once

#include <cstdint>
#include <cassert>
#include <vector>
#include <utility>
#include <type_traits>

namespace suffer::core {

struct SlotHandle
{
    static constexpr uint32_t IndexBits = 20;
    static constexpr uint32_t GenerationBits = 12;
    static constexpr uint32_t MaxSlots = (1u << IndexBits) - 1u;

    static_assert(IndexBits + GenerationBits == sizeof(uint32_t) * 8);

    uint32_t Index : IndexBits{ 0 };
    uint32_t Generation : GenerationBits{ 0 };

    constexpr bool operator==(const SlotHandle&) const noexcept = default;
    [[nodiscard]] constexpr bool IsValid() const noexcept { return Generation > 0; }
};

static_assert(sizeof(SlotHandle) == sizeof(uint32_t));

template<typename T>
class SlotMap
{
private:
    struct Slot
    {
        uint32_t DataIndex : SlotHandle::IndexBits{ 0 };
        uint32_t Generation : SlotHandle::GenerationBits{ 1 };
    };

    static_assert(sizeof(Slot) == sizeof(uint32_t));

    static constexpr uint32_t INVALID_INDEX = SlotHandle::MaxSlots;

    std::vector<Slot> m_Slots;
    uint32_t m_FreeHead{ INVALID_INDEX };

    std::vector<T> m_Data;
    std::vector<uint32_t> m_Erase;

public:
    SlotMap() = default;
    ~SlotMap() noexcept = default;

    SlotMap(const SlotMap&) = delete;
    SlotMap& operator=(const SlotMap&) = delete;

    SlotMap(SlotMap&& other) noexcept = delete;
    SlotMap& operator=(SlotMap&& other) noexcept = delete;

    void Reserve(uint32_t capacity)
    {
        m_Slots.reserve(capacity);
        m_Data.reserve(capacity);
        m_Erase.reserve(capacity);
    }

    [[nodiscard]] uint32_t SlotCapacity() const noexcept { return static_cast<uint32_t>(m_Slots.capacity()); }
    [[nodiscard]] uint32_t SlotCount() const noexcept { return static_cast<uint32_t>(m_Slots.size()); }
    [[nodiscard]] uint32_t Capacity() const noexcept { return static_cast<uint32_t>(m_Data.capacity()); }
    [[nodiscard]] uint32_t Count() const noexcept { return static_cast<uint32_t>(m_Data.size()); }
    [[nodiscard]] bool Empty() const noexcept { return m_Data.empty(); }

    [[nodiscard]] bool IsValid(SlotHandle handle) const noexcept
    {
        return handle.Generation > 0
            && handle.Index < m_Slots.size()
            && m_Slots[handle.Index].Generation == handle.Generation;
    }

    template<typename... Args>
    [[nodiscard]] SlotHandle EmplaceBack(Args&&... args)
    {
        assert(m_FreeHead != INVALID_INDEX || m_Slots.size() < INVALID_INDEX);
        const auto dataIndex = static_cast<uint32_t>(m_Data.size());
        m_Data.emplace_back(std::forward<Args>(args)...);

        uint32_t slotIndex{};

        if (m_FreeHead != INVALID_INDEX)
        {
            slotIndex = m_FreeHead;
            m_FreeHead = m_Slots[m_FreeHead].DataIndex;
            m_Slots[slotIndex].DataIndex = dataIndex;
        }
        else
        {
            slotIndex = static_cast<uint32_t>(m_Slots.size());
            m_Slots.emplace_back(Slot{ .DataIndex{ dataIndex }, .Generation{ 1 } });
        }

        m_Erase.push_back(slotIndex);

        return SlotHandle{ .Index = slotIndex, .Generation = m_Slots[slotIndex].Generation };
    }

    [[nodiscard]] SlotHandle PushBack(const T& value)
    {
        return EmplaceBack(value);
    }

    [[nodiscard]] SlotHandle PushBack(T&& value)
    {
        return EmplaceBack(std::move(value));
    }

    [[nodiscard]] T& Get(SlotHandle handle) noexcept
    {
        assert(IsValid(handle));
        return m_Data[m_Slots[handle.Index].DataIndex];
    }

    [[nodiscard]] const T& Get(SlotHandle handle) const noexcept
    {
        assert(IsValid(handle));
        return m_Data[m_Slots[handle.Index].DataIndex];
    }

    [[nodiscard]] T* TryGet(SlotHandle handle) noexcept
    {
        if (IsValid(handle))
        {
            return &m_Data[m_Slots[handle.Index].DataIndex];
        }

        return nullptr;
    }

    [[nodiscard]] const T* TryGet(SlotHandle handle) const noexcept
    {
        if (IsValid(handle))
        {
            return &m_Data[m_Slots[handle.Index].DataIndex];
        }

        return nullptr;
    }

    // NOLINTBEGIN(readability-identifier-naming)
    [[nodiscard]] std::vector<T>::iterator begin() noexcept { return m_Data.begin(); }
    [[nodiscard]] std::vector<T>::iterator end() noexcept { return m_Data.end(); }
    [[nodiscard]] std::vector<T>::const_iterator begin() const noexcept { return m_Data.begin(); }
    [[nodiscard]] std::vector<T>::const_iterator end() const noexcept { return m_Data.end(); }
    [[nodiscard]] std::vector<T>::reverse_iterator rbegin() noexcept { return m_Data.rbegin(); }
    [[nodiscard]] std::vector<T>::reverse_iterator rend() noexcept { return m_Data.rend(); }
    [[nodiscard]] std::vector<T>::const_reverse_iterator rbegin() const noexcept { return m_Data.rbegin(); }
    [[nodiscard]] std::vector<T>::const_reverse_iterator rend() const noexcept { return m_Data.rend(); }
    // NOLINTEND(readability-identifier-naming)

    bool Erase(SlotHandle handle) noexcept(std::is_nothrow_move_assignable_v<T>)
    {
        if (!IsValid(handle))
        {
            return false;
        }

        Slot& slotToErase = m_Slots[handle.Index];

        const uint32_t dataIndex = slotToErase.DataIndex;
        const auto lastDataIndex = static_cast<uint32_t>(m_Data.size() - 1);

        if (dataIndex != lastDataIndex)
        {
            const uint32_t movedSlotIndex = m_Erase[lastDataIndex];
            m_Data[dataIndex] = std::move(m_Data[lastDataIndex]);
            m_Erase[dataIndex] = movedSlotIndex;
            m_Slots[movedSlotIndex].DataIndex = dataIndex;
        }

        m_Data.pop_back();
        m_Erase.pop_back();

        ++slotToErase.Generation;
        if (slotToErase.Generation == 0)
        {
            slotToErase.Generation = 1;
        }

        slotToErase.DataIndex = m_FreeHead;
        m_FreeHead = handle.Index;

        return true;
    }

    void Clear() noexcept
    {
        for (const uint32_t slotIndex : m_Erase)
        {
            Slot& slot = m_Slots[slotIndex];

            ++slot.Generation;
            if (slot.Generation == 0)
            {
                slot.Generation = 1;
            }

            slot.DataIndex = m_FreeHead;
            m_FreeHead = slotIndex;
        }

        m_Data.clear();
        m_Erase.clear();
    }
};

}
