#pragma once

// c++ std
#include <cstdint>

#define ENUM_CLASS_FLAG_OPERATORS(T) \
    [[nodiscard]] constexpr T operator | (T a, T b) noexcept { return T(uint32_t(a) | uint32_t(b)); } \
    [[nodiscard]] constexpr T operator & (T a, T b) noexcept { return T(uint32_t(a) & uint32_t(b)); } /* NOLINT(bugprone-macro-parentheses) */ \
    [[nodiscard]] constexpr T operator ~ (T a) noexcept { return T(~uint32_t(a)); } /* NOLINT(bugprone-macro-parentheses) */ \
    [[nodiscard]] constexpr bool operator !(T a) noexcept { return uint32_t(a) == 0; } \
    [[nodiscard]] constexpr bool operator ==(T a, uint32_t b) noexcept { return uint32_t(a) == b; } \
    [[nodiscard]] constexpr bool operator !=(T a, uint32_t b) noexcept { return uint32_t(a) != b; }

#if defined(_WIN32)
#define SUFFER_PLATFORM_WINDOWS 1
#elif defined(__linux__)
#define SUFFER_PLATFORM_LINUX 1
#elif defined(__APPLE__)
#define SUFFER_PLATFORM_MACOS 1
#else
#error "Unsupported platform"
#endif
