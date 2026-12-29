// std
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Serialization.h>
#include <suffer/core/StringId.h>
#include <suffer/core/Uuid.h>

using suffer::core::BinaryReader;
using suffer::core::BinaryWriter;
using suffer::core::StringId;
using suffer::core::Uuid;
using namespace suffer::core::literals;

TEST_CASE("BinaryWriter and BinaryReader round-trip all supported types", "[core][Serialization]")
{
    const Uuid expectedUuid = Uuid::generateV7();
    const StringId expectedSid = "bomb_blast"_sid;
    const std::vector<std::byte> expectedBlob{ std::byte{ 0x10 }, std::byte{ 0x20 }, std::byte{ 0xFF } };

    BinaryWriter writer{};
    writer.write(true);
    writer.write(false);
    writer.write(static_cast<std::uint8_t>(0xAB));
    writer.write(static_cast<std::int16_t>(-12345));
    writer.write(static_cast<std::uint32_t>(0x12345678u));
    writer.write(static_cast<std::int64_t>(-9876543210123LL));
    writer.write(3.25f);
    writer.write(-42.125);
    writer.write(expectedSid);
    writer.write(expectedUuid);
    writer.writeString("hello bomberman");
    writer.writeString("");
    writer.writeBlob(expectedBlob);

    BinaryReader reader{ writer.bytes() };

    bool b1 = false;
    bool b2 = true;
    std::uint8_t u8 = 0;
    std::int16_t i16 = 0;
    std::uint32_t u32 = 0;
    std::int64_t i64 = 0;
    float f32 = 0.0f;
    double f64 = 0.0;
    StringId sid{};
    Uuid uuid{};
    std::string text;
    std::string emptyText{ "non-empty" };
    std::vector<std::byte> blob;

    REQUIRE(reader.read(b1));
    REQUIRE(reader.read(b2));
    REQUIRE(reader.read(u8));
    REQUIRE(reader.read(i16));
    REQUIRE(reader.read(u32));
    REQUIRE(reader.read(i64));
    REQUIRE(reader.read(f32));
    REQUIRE(reader.read(f64));
    REQUIRE(reader.read(sid));
    REQUIRE(reader.read(uuid));
    REQUIRE(reader.readString(text));
    REQUIRE(reader.readString(emptyText));
    REQUIRE(reader.readBlob(blob));

    CHECK(reader.ok());
    CHECK(reader.isAtEnd());
    CHECK(b1 == true);
    CHECK(b2 == false);
    CHECK(u8 == 0xAB);
    CHECK(i16 == -12345);
    CHECK(u32 == 0x12345678u);
    CHECK(i64 == -9876543210123LL);
    CHECK(f32 == 3.25f);
    CHECK(f64 == -42.125);
    CHECK(sid == expectedSid);
    CHECK(uuid == expectedUuid);
    CHECK(text == "hello bomberman");
    CHECK(emptyText.empty());
    CHECK(blob == expectedBlob);
}

TEST_CASE("BinaryWriter encodes integers in little-endian order", "[core][Serialization]")
{
    BinaryWriter writer{};
    writer.write(static_cast<std::uint32_t>(0x11223344u));

    const auto bytes = writer.bytes();
    REQUIRE(bytes.size() == 4);
    CHECK(bytes[0] == std::byte{ 0x44 });
    CHECK(bytes[1] == std::byte{ 0x33 });
    CHECK(bytes[2] == std::byte{ 0x22 });
    CHECK(bytes[3] == std::byte{ 0x11 });
}

TEST_CASE("BinaryReader guards bounds, malformed bools and oversized lengths", "[core][Serialization]")
{
    // Out-of-bounds read triggers sticky error
    {
        const std::array<std::byte, 2> raw{ std::byte{ 1 }, std::byte{ 2 } };
        BinaryReader reader{ raw };

        std::uint32_t value = 0;
        CHECK_FALSE(reader.read(value));
        CHECK(reader.hasError());

        // Sticky error blocks even smaller subsequent reads
        std::uint8_t byte = 0;
        CHECK_FALSE(reader.read(byte));
    }

    // Corrupted bool (> 1) is rejected
    {
        const std::array<std::byte, 1> raw{ std::byte{ 2 } };
        BinaryReader reader{ raw };
        bool flag = false;
        CHECK_FALSE(reader.read(flag));
        CHECK(reader.hasError());
    }

    // Malicious huge string length does not allocate or crash
    {
        BinaryWriter writer{};
        writer.write(static_cast<std::uint32_t>(0xFFFFFFFFu));

        BinaryReader reader{ writer.bytes() };
        std::string out;
        CHECK_FALSE(reader.readString(out));
        CHECK(reader.hasError());
        CHECK(out.empty());
    }

    // Enforcing custom maxLength on valid buffer
    {
        BinaryWriter writer{};
        writer.writeString("too long string");

        BinaryReader reader{ writer.bytes() };
        std::string out;
        CHECK_FALSE(reader.readString(out, 4));
        CHECK(reader.hasError());
    }
}
