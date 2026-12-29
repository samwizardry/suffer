#pragma once

// std
#include <array>
#include <bit>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <vector>

// deps
#include <suffer/core/Assert.h>
#include <suffer/core/StringId.h>
#include <suffer/core/Uuid.h>

namespace suffer::core {

namespace detail {

template <std::integral T>
[[nodiscard]] constexpr T toLittleEndian(T value) noexcept
{
    if constexpr (std::endian::native == std::endian::big && sizeof(T) > 1)
    {
        return std::byteswap(value);
    }
    else
    {
        return value;
    }
}

template <std::integral T>
[[nodiscard]] constexpr T fromLittleEndian(T value) noexcept
{
    return toLittleEndian(value);
}

}

class BinaryWriter
{
private:
    std::vector<std::byte> m_ownedBuffer;
    std::vector<std::byte>* m_buffer{ &m_ownedBuffer };

public:
    BinaryWriter() = default;

    explicit BinaryWriter(std::vector<std::byte>& externalBuffer) noexcept
        : m_buffer{ &externalBuffer }
    {
    }

    ~BinaryWriter() = default;

    BinaryWriter(const BinaryWriter&) = delete;
    BinaryWriter& operator=(const BinaryWriter&) = delete;
    BinaryWriter(BinaryWriter&&) = delete;
    BinaryWriter& operator=(BinaryWriter&&) = delete;

    void reserve(std::size_t capacityBytes)
    {
        m_buffer->reserve(capacityBytes);
    }

    void clear() noexcept
    {
        m_buffer->clear();
    }

    [[nodiscard]] std::size_t size() const noexcept { return m_buffer->size(); }
    [[nodiscard]] bool empty() const noexcept { return m_buffer->empty(); }
    [[nodiscard]] std::span<const std::byte> bytes() const noexcept { return *m_buffer; }

    void writeBytes(std::span<const std::byte> data)
    {
        if (data.empty())
        {
            return;
        }

        const std::size_t oldSize = m_buffer->size();
        m_buffer->resize(oldSize + data.size());
        std::memcpy(m_buffer->data() + oldSize, data.data(), data.size());
    }

    void write(bool value)
    {
        write(static_cast<std::uint8_t>(value ? 1u : 0u));
    }

    template <std::integral T> requires (!std::same_as<T, bool>) void write(T value)
    {
        const T encoded = detail::toLittleEndian(value);
        writeBytes(std::as_bytes(std::span{ &encoded, 1 }));
    }

    void write(float value)
    {
        write(std::bit_cast<std::uint32_t>(value));
    }

    void write(double value)
    {
        write(std::bit_cast<std::uint64_t>(value));
    }

    void write(StringId id)
    {
        write(id.value());
    }

    void write(const Uuid& uuid)
    {
        writeBytes(std::as_bytes(std::span{ uuid.bytes() }));
    }

    void writeString(std::string_view text)
    {
        SUFFER_ASSERT(text.size() <= std::numeric_limits<std::uint32_t>::max());
        write(static_cast<std::uint32_t>(text.size()));
        writeBytes(std::as_bytes(std::span{ text.data(), text.size() }));
    }

    void writeBlob(std::span<const std::byte> data)
    {
        SUFFER_ASSERT(data.size() <= std::numeric_limits<std::uint32_t>::max());
        write(static_cast<std::uint32_t>(data.size()));
        writeBytes(data);
    }
};

class BinaryReader
{
public:
    static constexpr std::size_t DefaultMaxStringLength = static_cast<std::size_t>(64u * 1024u);
    static constexpr std::size_t DefaultMaxBlobLength = static_cast<std::size_t>(16u * 1024u * 1024u);

private:
    std::span<const std::byte> m_buffer;
    std::size_t m_offset{ 0 };
    bool m_error{ false };

public:
    explicit constexpr BinaryReader(std::span<const std::byte> buffer) noexcept
        : m_buffer{ buffer }
    {
    }

    [[nodiscard]] constexpr std::size_t size() const noexcept { return m_buffer.size(); }
    [[nodiscard]] constexpr std::size_t offset() const noexcept { return m_offset; }
    [[nodiscard]] constexpr std::size_t remaining() const noexcept { return m_buffer.size() - m_offset; }
    [[nodiscard]] constexpr bool isAtEnd() const noexcept { return m_offset == m_buffer.size(); }
    [[nodiscard]] constexpr bool hasError() const noexcept { return m_error; }
    [[nodiscard]] constexpr bool ok() const noexcept { return !m_error; }

    bool skip(std::size_t byteCount) noexcept
    {
        if (m_error || byteCount > remaining())
        {
            m_error = true;
            return false;
        }

        m_offset += byteCount;
        return true;
    }

    [[nodiscard]] std::span<const std::byte> readBytesView(std::size_t byteCount) noexcept
    {
        if (m_error || byteCount > remaining())
        {
            m_error = true;
            return {};
        }

        const auto view = m_buffer.subspan(m_offset, byteCount);
        m_offset += byteCount;
        return view;
    }

    bool readBytes(std::span<std::byte> out) noexcept
    {
        const auto view = readBytesView(out.size());
        if (m_error)
        {
            return false;
        }

        if (!out.empty())
        {
            std::memcpy(out.data(), view.data(), out.size());
        }

        return true;
    }

    bool read(bool& out) noexcept
    {
        std::uint8_t raw = 0;
        if (!read(raw))
        {
            return false;
        }

        if (raw > 1u)
        {
            m_error = true;
            return false;
        }

        out = (raw != 0u);
        return true;
    }

    template <std::integral T> requires (!std::same_as<T, bool>)
        bool read(T& out) noexcept
    {
        const auto view = readBytesView(sizeof(T));
        if (m_error)
        {
            return false;
        }

        T encoded{};
        std::memcpy(&encoded, view.data(), sizeof(T));
        out = detail::fromLittleEndian(encoded);
        return true;
    }

    bool read(float& out) noexcept
    {
        std::uint32_t bits = 0;
        if (!read(bits))
        {
            return false;
        }

        out = std::bit_cast<float>(bits);
        return true;
    }

    bool read(double& out) noexcept
    {
        std::uint64_t bits = 0;
        if (!read(bits))
        {
            return false;
        }

        out = std::bit_cast<double>(bits);
        return true;
    }

    bool read(StringId& out) noexcept
    {
        std::uint64_t hash = 0;
        if (!read(hash))
        {
            return false;
        }

        out = StringId::fromHash(hash);
        return true;
    }

    bool read(Uuid& out) noexcept
    {
        std::array<std::uint8_t, Uuid::ByteCount> rawBytes{};
        if (!readBytes(std::as_writable_bytes(std::span{ rawBytes })))
        {
            return false;
        }

        out = Uuid{ rawBytes };
        return true;
    }

    bool readString(std::string& out, std::size_t maxLength = DefaultMaxStringLength)
    {
        std::uint32_t length = 0;
        if (!read(length))
        {
            return false;
        }

        if (length > maxLength || length > remaining())
        {
            m_error = true;
            return false;
        }

        const auto view = readBytesView(length);
        out.resize(length);
        if (length > 0)
        {
            std::memcpy(out.data(), view.data(), length);
        }

        return true;
    }

    bool readBlob(std::vector<std::byte>& out, std::size_t maxLength = DefaultMaxBlobLength)
    {
        std::uint32_t length = 0;
        if (!read(length))
        {
            return false;
        }

        if (length > maxLength || length > remaining())
        {
            m_error = true;
            return false;
        }

        const auto view = readBytesView(length);
        out.resize(length);
        if (length > 0)
        {
            std::memcpy(out.data(), view.data(), length);
        }

        return true;
    }
};

}
