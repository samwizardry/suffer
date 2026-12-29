#pragma once

// std
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <new>
#include <span>
#include <type_traits>
#include <utility>

// deps
#include <suffer/core/Assert.h>

namespace suffer::core {

template <typename T, std::size_t InlineCapacity> requires (InlineCapacity > 0)
class SmallVector
{
private:
    alignas(T) std::byte m_inlineStorage[sizeof(T) * InlineCapacity];
    T* m_data{ inlineData() };
    std::size_t m_size{ 0 };
    std::size_t m_capacity{ InlineCapacity };

    [[nodiscard]] T* inlineData() noexcept
    {
        return reinterpret_cast<T*>(m_inlineStorage);
    }

    [[nodiscard]] const T* inlineData() const noexcept
    {
        return reinterpret_cast<const T*>(m_inlineStorage);
    }

    [[nodiscard]] static T* allocateRaw(std::size_t count)
    {
        return static_cast<T*>(::operator new(count * sizeof(T), std::align_val_t{ alignof(T) }));
    }

    static void deallocateRaw(T* ptr) noexcept
    {
        ::operator delete(ptr, std::align_val_t{ alignof(T) });
    }

    void reallocate(std::size_t newCapacity)
    {
        T* newData = allocateRaw(newCapacity);

        for (std::size_t i = 0; i < m_size; ++i)
        {
            std::construct_at(newData + i, std::move(m_data[i]));
        }

        std::destroy_n(m_data, m_size);
        if (!isInline())
        {
            deallocateRaw(m_data);
        }

        m_data = newData;
        m_capacity = newCapacity;
    }

public:
    using value_type = T;
    using iterator = T*;
    using const_iterator = const T*;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

    SmallVector() noexcept = default;

    SmallVector(std::initializer_list<T> list) requires std::copy_constructible<T>
    {
        reserve(list.size());
        for (const T& item : list)
        {
            std::construct_at(m_data + m_size, item);
            ++m_size;
        }
    }

    ~SmallVector() noexcept
    {
        clear();
        if (!isInline())
        {
            deallocateRaw(m_data);
        }
    }

    SmallVector(const SmallVector& other) requires std::copy_constructible<T>
    {
        reserve(other.m_size);
        for (std::size_t i = 0; i < other.m_size; ++i)
        {
            std::construct_at(m_data + i, other.m_data[i]);
        }
        m_size = other.m_size;
    }

    SmallVector& operator=(const SmallVector& other) requires std::copy_constructible<T>
    {
        if (this == &other)
        {
            return *this;
        }

        clear();
        reserve(other.m_size);
        for (std::size_t i = 0; i < other.m_size; ++i)
        {
            std::construct_at(m_data + i, other.m_data[i]);
        }
        m_size = other.m_size;
        return *this;
    }

    SmallVector(SmallVector&& other) noexcept(std::is_nothrow_move_constructible_v<T>)
    {
        if (other.isInline())
        {
            for (std::size_t i = 0; i < other.m_size; ++i)
            {
                std::construct_at(m_data + i, std::move(other.m_data[i]));
            }
            m_size = other.m_size;
            other.clear();
        }
        else
        {
            m_data = other.m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;

            other.m_data = other.inlineData();
            other.m_size = 0;
            other.m_capacity = InlineCapacity;
        }
    }

    SmallVector& operator=(SmallVector&& other) noexcept(std::is_nothrow_move_constructible_v<T>)
    {
        if (this == &other)
        {
            return *this;
        }

        clear();
        if (!isInline())
        {
            deallocateRaw(m_data);
            m_data = inlineData();
            m_capacity = InlineCapacity;
        }

        if (other.isInline())
        {
            for (std::size_t i = 0; i < other.m_size; ++i)
            {
                std::construct_at(m_data + i, std::move(other.m_data[i]));
            }
            m_size = other.m_size;
            other.clear();
        }
        else
        {
            m_data = other.m_data;
            m_size = other.m_size;
            m_capacity = other.m_capacity;

            other.m_data = other.inlineData();
            other.m_size = 0;
            other.m_capacity = InlineCapacity;
        }

        return *this;
    }

    [[nodiscard]] std::size_t size() const noexcept { return m_size; }
    [[nodiscard]] std::size_t capacity() const noexcept { return m_capacity; }
    [[nodiscard]] bool empty() const noexcept { return m_size == 0; }
    [[nodiscard]] bool isInline() const noexcept { return m_data == inlineData(); }

    [[nodiscard]] T* data() noexcept { return m_data; }
    [[nodiscard]] const T* data() const noexcept { return m_data; }

    [[nodiscard]] std::span<T> span() noexcept { return { m_data, m_size }; }
    [[nodiscard]] std::span<const T> span() const noexcept { return { m_data, m_size }; }

    [[nodiscard]] T& operator[](std::size_t index) noexcept
    {
        SUFFER_ASSERT(index < m_size);
        return m_data[index];
    }

    [[nodiscard]] const T& operator[](std::size_t index) const noexcept
    {
        SUFFER_ASSERT(index < m_size);
        return m_data[index];
    }

    [[nodiscard]] T& front() noexcept
    {
        SUFFER_ASSERT(m_size > 0);
        return m_data[0];
    }

    [[nodiscard]] const T& front() const noexcept
    {
        SUFFER_ASSERT(m_size > 0);
        return m_data[0];
    }

    [[nodiscard]] T& back() noexcept
    {
        SUFFER_ASSERT(m_size > 0);
        return m_data[m_size - 1u];
    }

    [[nodiscard]] const T& back() const noexcept
    {
        SUFFER_ASSERT(m_size > 0);
        return m_data[m_size - 1u];
    }

    [[nodiscard]] iterator begin() noexcept { return m_data; }
    [[nodiscard]] iterator end() noexcept { return m_data + m_size; }
    [[nodiscard]] const_iterator begin() const noexcept { return m_data; }
    [[nodiscard]] const_iterator end() const noexcept { return m_data + m_size; }
    [[nodiscard]] const_iterator cbegin() const noexcept { return m_data; }
    [[nodiscard]] const_iterator cend() const noexcept { return m_data + m_size; }
    [[nodiscard]] reverse_iterator rbegin() noexcept { return reverse_iterator{ end() }; }
    [[nodiscard]] reverse_iterator rend() noexcept { return reverse_iterator{ begin() }; }
    [[nodiscard]] const_reverse_iterator rbegin() const noexcept { return const_reverse_iterator{ end() }; }
    [[nodiscard]] const_reverse_iterator rend() const noexcept { return const_reverse_iterator{ begin() }; }
    [[nodiscard]] const_reverse_iterator crbegin() const noexcept { return rbegin(); }
    [[nodiscard]] const_reverse_iterator crend() const noexcept { return rend(); }

    void reserve(std::size_t newCapacity)
    {
        if (newCapacity <= m_capacity)
        {
            return;
        }

        reallocate(std::max(newCapacity, m_capacity * 2u));
    }

    template <typename... Args>
    T& emplaceBack(Args&&... args)
    {
        if (m_size == m_capacity)
        {
            const std::size_t newCapacity = m_capacity * 2u;
            T* newData = allocateRaw(newCapacity);

            std::construct_at(newData + m_size, std::forward<Args>(args)...);

            for (std::size_t i = 0; i < m_size; ++i)
            {
                std::construct_at(newData + i, std::move(m_data[i]));
            }

            std::destroy_n(m_data, m_size);
            if (!isInline())
            {
                deallocateRaw(m_data);
            }

            m_data = newData;
            m_capacity = newCapacity;
            ++m_size;
            return m_data[m_size - 1u];
        }

        T* element = std::construct_at(m_data + m_size, std::forward<Args>(args)...);
        ++m_size;
        return *element;
    }

    void pushBack(const T& value) requires std::copy_constructible<T>
    {
        emplaceBack(value);
    }

    void pushBack(T&& value)
    {
        emplaceBack(std::move(value));
    }

    void popBack() noexcept
    {
        SUFFER_ASSERT(m_size > 0);
        --m_size;
        std::destroy_at(m_data + m_size);
    }

    void clear() noexcept
    {
        std::destroy_n(m_data, m_size);
        m_size = 0;
    }

    [[nodiscard]] bool operator==(const SmallVector& other) const requires std::equality_comparable<T>
    {
        return m_size == other.m_size && std::equal(begin(), end(), other.begin());
    }
};

}
