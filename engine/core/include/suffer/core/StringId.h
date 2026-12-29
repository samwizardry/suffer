#pragma once

// std
#include <compare>
#include <cstddef>
#include <cstdint>
#include <format>
#include <functional>
#include <string_view>

// deps
#include <suffer/core/Hash.h>

namespace suffer::core {

class StringId
{
private:
    std::uint64_t m_hash{ 0 };

    explicit constexpr StringId(std::uint64_t hash) noexcept
        : m_hash{ hash }
    {
    }

public:
    [[nodiscard]] static constexpr std::uint64_t computeHash(std::string_view sv) noexcept
    {
        if (sv.empty())
        {
            return 0;
        }

        const std::uint64_t hash = fnv1a64(sv);
        return hash == 0 ? 1ull : hash;
    }

    constexpr StringId() noexcept = default;

    consteval explicit StringId(std::string_view literal) noexcept
        : m_hash{ computeHash(literal) }
    {
    }

    [[nodiscard]] static constexpr StringId fromHash(std::uint64_t hash) noexcept
    {
        return StringId{ hash };
    }

    [[nodiscard]] static StringId fromRuntime(std::string_view sv);

    [[nodiscard]] constexpr std::uint64_t value() const noexcept { return m_hash; }
    [[nodiscard]] constexpr bool isValid() const noexcept { return m_hash != 0; }
    [[nodiscard]] constexpr explicit operator bool() const noexcept { return isValid(); }

    [[nodiscard]] std::string_view debugString() const;

    [[nodiscard]] constexpr bool operator==(const StringId&) const noexcept = default;
    [[nodiscard]] constexpr auto operator<=>(const StringId&) const noexcept = default;
};

namespace literals {

[[nodiscard]] consteval StringId operator""_sid(const char* str, std::size_t len) noexcept
{
    return StringId{ std::string_view{ str, len } };
}

}

using namespace literals;

}

template <>
struct std::hash<suffer::core::StringId>
{
    [[nodiscard]] std::size_t operator()(suffer::core::StringId id) const noexcept
    {
        return static_cast<std::size_t>(id.value());
    }
};

template <>
struct std::formatter<suffer::core::StringId>
{
    constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    auto format(suffer::core::StringId id, std::format_context& ctx) const
    {
        if (const auto text = id.debugString(); !text.empty())
        {
            return std::format_to(ctx.out(), "{}", text);
        }

        return std::format_to(ctx.out(), "0x{:016X}", id.value());
    }
};
