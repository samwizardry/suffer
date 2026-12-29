// decl
#include <suffer/core/Uuid.h>

// std
#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <format>
#include <optional>
#include <random>
#include <string>
#include <string_view>

// deps
#include <suffer/core/Result.h>

namespace suffer::core {

namespace {

std::mt19937_64& threadRng()
{
    thread_local std::mt19937_64 rng = []()
        {
            std::random_device rd{};
            std::seed_seq seed{ rd(), rd(), rd(), rd() };
            return std::mt19937_64{ seed };
        }();
    return rng;
}

void writeU64BE(std::uint8_t* dst, std::uint64_t value) noexcept
{
    for (std::size_t i = 0; i < 8; ++i)
    {
        dst[i] = static_cast<std::uint8_t>((value >> ((7u - i) * 8u)) & 0xFFu);
    }
}

[[nodiscard]] std::optional<std::uint8_t> parseHexNibble(char c) noexcept
{
    if (c >= '0' && c <= '9')
    {
        return static_cast<std::uint8_t>(c - '0');
    }
    if (c >= 'a' && c <= 'f')
    {
        return static_cast<std::uint8_t>(c - 'a' + 10);
    }
    if (c >= 'A' && c <= 'F')
    {
        return static_cast<std::uint8_t>(c - 'A' + 10);
    }
    return std::nullopt;
}

}

Uuid Uuid::generateV4()
{
    auto& rng = threadRng();
    std::array<std::uint8_t, ByteCount> bytes{};
    writeU64BE(bytes.data(), rng());
    writeU64BE(bytes.data() + 8, rng());

    // RFC 9562: version 4 (0100) and variant (10xx)
    bytes[6] = static_cast<std::uint8_t>((bytes[6] & 0x0Fu) | 0x40u);
    bytes[8] = static_cast<std::uint8_t>((bytes[8] & 0x3Fu) | 0x80u);

    return Uuid{ bytes };
}

Uuid Uuid::generateV7()
{
    auto& rng = threadRng();

    const auto now = std::chrono::system_clock::now();
    const auto nowMs = static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count());

    thread_local std::uint64_t lastMs{ 0 };
    thread_local std::uint16_t sequence{ 0 };

    if (nowMs > lastMs)
    {
        lastMs = nowMs;
        sequence = static_cast<std::uint16_t>(rng() & 0x07FFu);
    }
    else if (sequence < 0x0FFFu)
    {
        ++sequence;
    }
    else
    {
        ++lastMs;
        sequence = 0;
    }

    std::array<std::uint8_t, ByteCount> bytes{};

    // 48-bit big-endian Unix timestamp in milliseconds
    bytes[0] = static_cast<std::uint8_t>((lastMs >> 40u) & 0xFFu);
    bytes[1] = static_cast<std::uint8_t>((lastMs >> 32u) & 0xFFu);
    bytes[2] = static_cast<std::uint8_t>((lastMs >> 24u) & 0xFFu);
    bytes[3] = static_cast<std::uint8_t>((lastMs >> 16u) & 0xFFu);
    bytes[4] = static_cast<std::uint8_t>((lastMs >> 8u) & 0xFFu);
    bytes[5] = static_cast<std::uint8_t>(lastMs & 0xFFu);

    // Version 7 (0111) + 12-bit monotonic sequence
    bytes[6] = static_cast<std::uint8_t>(0x70u | ((sequence >> 8u) & 0x0Fu));
    bytes[7] = static_cast<std::uint8_t>(sequence & 0xFFu);

    // 64 random bits with RFC 9562 variant (10xx)
    writeU64BE(bytes.data() + 8, rng());
    bytes[8] = static_cast<std::uint8_t>((bytes[8] & 0x3Fu) | 0x80u);

    return Uuid{ bytes };
}

Result<Uuid> Uuid::fromString(std::string_view text)
{
    if (text.size() != StringLength)
    {
        return makeError(ErrorCode::InvalidArgument, "UUID string must be 36 characters long");
    }

    if (text[8] != '-' || text[13] != '-' || text[18] != '-' || text[23] != '-')
    {
        return makeError(ErrorCode::InvalidArgument, "UUID string has invalid hyphen positions");
    }

    std::array<std::uint8_t, ByteCount> bytes{};
    std::size_t byteIndex = 0;

    for (std::size_t i = 0; i < StringLength; )
    {
        if (i == 8 || i == 13 || i == 18 || i == 23)
        {
            ++i;
            continue;
        }

        const auto hi = parseHexNibble(text[i]);
        const auto lo = parseHexNibble(text[i + 1]);
        if (!hi || !lo)
        {
            return makeError(ErrorCode::InvalidArgument, "UUID string contains non-hexadecimal characters");
        }

        bytes[byteIndex++] = static_cast<std::uint8_t>((*hi << 4u) | *lo);
        i += 2;
    }

    return Uuid{ bytes };
}

std::string Uuid::toString() const
{
    const auto& b = m_bytes;
    return std::format(
        "{:02x}{:02x}{:02x}{:02x}-{:02x}{:02x}-{:02x}{:02x}-{:02x}{:02x}-{:02x}{:02x}{:02x}{:02x}{:02x}{:02x}",
        b[0], b[1], b[2], b[3],
        b[4], b[5],
        b[6], b[7],
        b[8], b[9],
        b[10], b[11], b[12], b[13], b[14], b[15]);
}

}
