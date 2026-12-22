#pragma once

// std
#include <type_traits>
#include <memory>
#include <utility>
#include <cstddef>
#include <functional>

// NOLINTBEGIN(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum)
#ifdef SUFFER_CONFIG_DEBUG
#define SUFFER_ENABLE_ASSERTS 1
#define SUFFER_ENABLE_GPU_VALIDATION 1
#define SUFFER_ENABLE_SHADER_DEBUG 1
#define SUFFER_ENABLE_DEV_TOOLS 1
#elif defined(SUFFER_CONFIG_DEVELOPMENT)
#define SUFFER_ENABLE_ASSERTS 1
#define SUFFER_ENABLE_GPU_VALIDATION 0
#define SUFFER_ENABLE_SHADER_DEBUG 0
#define SUFFER_ENABLE_DEV_TOOLS 1
#elif defined(SUFFER_CONFIG_SHIPPING)
#define SUFFER_ENABLE_ASSERTS 0
#define SUFFER_ENABLE_GPU_VALIDATION 0
#define SUFFER_ENABLE_SHADER_DEBUG 0
#define SUFFER_ENABLE_DEV_TOOLS 0
#else
#error "Unknown build configuration!"
#endif
// NOLINTEND(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum)

// NOLINTBEGIN(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum)
#ifdef _WIN32
#define SUFFER_PLATFORM_WINDOWS 1
#elif defined(__linux__)
#define SUFFER_PLATFORM_LINUX 1
#elif defined(__APPLE__)
#define SUFFER_PLATFORM_MACOS 1
#else
#error "Unsupported platform!"
#endif
// NOLINTEND(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum)

#ifdef SUFFER_PLATFORM_LINUX
#include <csignal>
#endif

// NOLINTBEGIN(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum)
#ifdef _MSC_VER
#define SUFFER_DEBUGBREAK() __debugbreak()
#define SUFFER_COMPILER_UNREACHABLE() __assume(false)
#elif defined(__clang__)
#define SUFFER_DEBUGBREAK() __builtin_debugtrap()
#define SUFFER_COMPILER_UNREACHABLE() __builtin_unreachable()
#elif defined(__GNUC__)
#define SUFFER_DEBUGBREAK() ::std::raise(SIGTRAP)
#define SUFFER_COMPILER_UNREACHABLE() __builtin_unreachable()
#else
#error "Unsupported compiler!"
#endif
// NOLINTEND(cppcoreguidelines-macro-usage, cppcoreguidelines-macro-to-enum, modernize-macro-to-enum)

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
