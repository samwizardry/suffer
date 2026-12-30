// std
#include <array>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <ios>
#include <system_error>
#include <utility>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Utils.h>
#include <suffer/core/Uuid.h>

namespace {

struct TempFileGuard
{
    std::filesystem::path path;

    explicit TempFileGuard(std::filesystem::path filePath)
        : path{ std::move(filePath) }
    {
    }

    ~TempFileGuard()
    {
        std::error_code ec;
        std::filesystem::remove(path, ec);
    }

    TempFileGuard(const TempFileGuard&) = delete;
    TempFileGuard& operator=(const TempFileGuard&) = delete;
    TempFileGuard(TempFileGuard&&) = delete;
    TempFileGuard& operator=(TempFileGuard&&) = delete;
};

}

TEST_CASE("readBinaryFile reads binary content and handles missing or empty files", "[core][Utils]")
{
    const auto tempDir = std::filesystem::temp_directory_path();

    // Missing file
    const auto missingPath = tempDir / ("suffer_missing_" + suffer::core::Uuid::generateV4().toString() + ".bin");
    CHECK(suffer::core::readBinaryFile(missingPath).empty());

    // Empty file
    {
        const TempFileGuard guard{ tempDir / ("suffer_empty_" + suffer::core::Uuid::generateV4().toString() + ".bin") };
        {
            std::ofstream out{ guard.path, std::ios::binary };
            REQUIRE(out.is_open());
        }
        CHECK(suffer::core::readBinaryFile(guard.path).empty());
    }

    // Binary file with null and high bytes
    {
        const TempFileGuard guard{ tempDir / ("suffer_data_" + suffer::core::Uuid::generateV4().toString() + ".bin") };
        const std::array<std::byte, 6> expected{
            std::byte{ 0x00 }, std::byte{ 0x1A }, std::byte{ 0x7F },
            std::byte{ 0x80 }, std::byte{ 0xFE }, std::byte{ 0xFF }
        };

        {
            std::ofstream out{ guard.path, std::ios::binary };
            REQUIRE(out.is_open());
            out.write(reinterpret_cast<const char*>(expected.data()), static_cast<std::streamsize>(expected.size()));
        }

        const std::vector<std::byte> actual = suffer::core::readBinaryFile(guard.path);
        REQUIRE(actual.size() == expected.size());
        for (std::size_t i = 0; i < expected.size(); ++i)
        {
            CHECK(actual[i] == expected[i]);
        }
    }
}
