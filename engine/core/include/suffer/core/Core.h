#pragma once

// std
#include <type_traits>
#include <memory>
#include <utility>
#include <cstddef>

// NOLINTBEGIN(cppcoreguidelines-macro-usage)
#ifdef _WIN32
#define SUFFER_PLATFORM_WINDOWS 1
#elif defined(__linux__)
#define SUFFER_PLATFORM_LINUX 1
#elif defined(__APPLE__)
#define SUFFER_PLATFORM_MACOS 1
#else
#error "Unsupported platform"
#endif
// NOLINTEND(cppcoreguidelines-macro-usage)

namespace suffer::core {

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

[[nodiscard]] constexpr size_t alignUp(size_t offset, size_t alignment) noexcept
{
    return (offset + alignment - 1) & ~(alignment - 1);
}

}

template <suffer::core::BitmaskEnum T>
[[nodiscard]] constexpr T operator|(T a, T b) noexcept
{
    using U = std::underlying_type_t<T>;
    return static_cast<T>(static_cast<U>(a) | static_cast<U>(b));
}

template <suffer::core::BitmaskEnum T>
[[nodiscard]] constexpr T operator&(T a, T b) noexcept
{
    using U = std::underlying_type_t<T>;
    return static_cast<T>(static_cast<U>(a) & static_cast<U>(b));
}

template <suffer::core::BitmaskEnum T>
[[nodiscard]] constexpr T operator~(T a) noexcept
{
    using U = std::underlying_type_t<T>;
    return static_cast<T>(~static_cast<U>(a));
}

template <suffer::core::BitmaskEnum T>
constexpr T& operator|=(T& a, T b) noexcept
{
    a = a | b;
    return a;
}
