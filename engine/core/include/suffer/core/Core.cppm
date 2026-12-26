export module suffer.core;

import std;

export namespace suffer::core {

template <typename T>
using Scope = std::unique_ptr<T>;

template <typename T, typename... Args>
[[nodiscard]] Scope<T> createScope(Args&&... args) {
    return std::make_unique<T>(std::forward<Args>(args)...);
}

template <typename T>
using Ref = std::shared_ptr<T>;

template <typename T, typename... Args>
[[nodiscard]] Ref<T> createRef(Args&&... args) {
    return std::make_shared<T>(std::forward<Args>(args)...);
}

template <typename T>
using WeakRef = std::weak_ptr<T>;

template <typename T>
inline constexpr bool EnableBitmaskOperators = false;

template <typename T>
concept BitmaskEnum = std::is_enum_v<T> && EnableBitmaskOperators<T>;

template <BitmaskEnum T>
[[nodiscard]] constexpr bool hasFlag(T value, T flag) noexcept
{
    using U = std::underlying_type_t<T>;
    return (static_cast<U>(value) & static_cast<U>(flag)) == static_cast<U>(flag);
}

[[nodiscard]] constexpr std::size_t alignUp(std::size_t offset, std::size_t alignment) noexcept
{
    return (offset + alignment - 1) & ~(alignment - 1);
}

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

export template <suffer::core::BitmaskEnum T>
[[nodiscard]] constexpr T operator|(T a, T b) noexcept
{
    using U = std::underlying_type_t<T>;
    return static_cast<T>(static_cast<U>(a) | static_cast<U>(b));
}

export template <suffer::core::BitmaskEnum T>
[[nodiscard]] constexpr T operator&(T a, T b) noexcept
{
    using U = std::underlying_type_t<T>;
    return static_cast<T>(static_cast<U>(a) & static_cast<U>(b));
}

export template <suffer::core::BitmaskEnum T>
[[nodiscard]] constexpr T operator~(T a) noexcept
{
    using U = std::underlying_type_t<T>;
    return static_cast<T>(~static_cast<U>(a));
}

export template <suffer::core::BitmaskEnum T>
constexpr T& operator|=(T& a, T b) noexcept
{
    a = a | b;
    return a;
}
