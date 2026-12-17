#pragma once

// std
#include <vector>
#include <fstream>
#include <ios>
#include <cstddef>
#include <filesystem>

namespace suffer::core {

[[nodiscard]] inline std::vector<std::byte> readBinaryFile(const std::filesystem::path& path)
{
    std::ifstream fs{ path, std::ios::binary | std::ios::ate };
    if (!fs)
    {
        return {};
    }

    const auto size = fs.tellg();
    if (size <= 0)
    {
        return {};
    }

    std::vector<std::byte> bytes{};
    bytes.resize(static_cast<size_t>(size));

    fs.seekg(0);
    if (!fs.read(reinterpret_cast<char*>(bytes.data()), size)) //NOLINT(cppcoreguidelines-pro-type-reinterpret-cast)
    {
        return {};
    }

    return bytes;
}

}
