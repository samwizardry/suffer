#pragma once

// std
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <string_view>

namespace suffer::core {

namespace detail {

[[nodiscard]] constexpr std::uint8_t toU8(std::byte b) noexcept
{
    return std::to_integer<std::uint8_t>(b);
}

[[nodiscard]] constexpr std::uint8_t toU8(char c) noexcept
{
    return static_cast<std::uint8_t>(c);
}

template <typename TByte>
[[nodiscard]] constexpr std::uint64_t fnv1a64Impl(const TByte* data, std::size_t length) noexcept
{
    constexpr std::uint64_t offsetBasis = 0xCBF29CE484222325ull;
    constexpr std::uint64_t prime = 0x100000001B3ull;

    std::uint64_t hash = offsetBasis;
    for (std::size_t i = 0; i < length; ++i)
    {
        hash ^= static_cast<std::uint64_t>(toU8(data[i]));
        hash *= prime;
    }

    return hash;
}

}

[[nodiscard]] constexpr std::uint64_t fnv1a64(std::span<const std::byte> data) noexcept
{
    return detail::fnv1a64Impl(data.data(), data.size());
}

[[nodiscard]] constexpr std::uint64_t fnv1a64(std::string_view text) noexcept
{
    return detail::fnv1a64Impl(text.data(), text.size());
}

[[nodiscard]] std::uint64_t xxHash64(std::span<const std::byte> data, std::uint64_t seed = 0) noexcept;
[[nodiscard]] std::uint64_t xxHash64(std::string_view text, std::uint64_t seed = 0) noexcept;

template <typename T>
inline void hashCombine(std::size_t& seed, const T& value) noexcept
{
    constexpr std::size_t goldenRatio = sizeof(std::size_t) == 8
        ? static_cast<std::size_t>(0x9e3779b97f4a7c15ull)
        : static_cast<std::size_t>(0x9e3779b9u);

    seed ^= std::hash<T>{}(value)+goldenRatio + (seed << 6u) + (seed >> 2u);
}

template <typename... Ts> requires (sizeof...(Ts) > 0)
[[nodiscard]] inline std::size_t hashValues(const Ts&... values) noexcept
{
    std::size_t seed = 0;
    (hashCombine(seed, values), ...);
    return seed;
}

}
