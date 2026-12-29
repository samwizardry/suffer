#pragma once

// std
#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <format>
#include <functional>
#include <string>
#include <string_view>

// deps
#include <suffer/core/Hash.h>
#include <suffer/core/Result.h>

namespace suffer::core {

class Uuid
{
public:
    static constexpr std::size_t ByteCount = 16;
    static constexpr std::size_t StringLength = 36;

private:
    std::array<std::uint8_t, ByteCount> m_bytes{};

public:
    constexpr Uuid() noexcept = default;

    explicit constexpr Uuid(const std::array<std::uint8_t, ByteCount>& bytes) noexcept
        : m_bytes{ bytes }
    {
    }

    [[nodiscard]] static Uuid generateV4();
    [[nodiscard]] static Uuid generateV7();
    [[nodiscard]] static Result<Uuid> fromString(std::string_view text);

    [[nodiscard]] std::string toString() const;

    [[nodiscard]] constexpr const std::array<std::uint8_t, ByteCount>& bytes() const noexcept { return m_bytes; }

    [[nodiscard]] constexpr bool isValid() const noexcept
    {
        for (const std::uint8_t byte : m_bytes)
        {
            if (byte != 0)
            {
                return true;
            }
        }
        return false;
    }

    [[nodiscard]] constexpr explicit operator bool() const noexcept { return isValid(); }

    [[nodiscard]] constexpr std::uint8_t version() const noexcept
    {
        return static_cast<std::uint8_t>(m_bytes[6] >> 4u);
    }

    [[nodiscard]] constexpr bool operator==(const Uuid&) const noexcept = default;
    [[nodiscard]] constexpr auto operator<=>(const Uuid&) const noexcept = default;
};

static_assert(sizeof(Uuid) == Uuid::ByteCount);

}

template <>
struct std::hash<suffer::core::Uuid>
{
    [[nodiscard]] std::size_t operator()(const suffer::core::Uuid& uuid) const noexcept
    {
        const auto& b = uuid.bytes();
        std::uint64_t hi = 0;
        std::uint64_t lo = 0;
        for (std::size_t i = 0; i < 8; ++i)
        {
            hi = (hi << 8u) | b[i];
            lo = (lo << 8u) | b[i + 8];
        }
        return suffer::core::hashValues(hi, lo);
    }
};

template <>
struct std::formatter<suffer::core::Uuid>
{
    constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    auto format(const suffer::core::Uuid& uuid, std::format_context& ctx) const
    {
        return std::format_to(ctx.out(), "{}", uuid.toString());
    }
};
