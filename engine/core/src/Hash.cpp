// decl
#include <suffer/core/Hash.h>

// std
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>

// deps
#include <xxhash.h>

namespace suffer::core {

std::uint64_t xxHash64(std::span<const std::byte> data, std::uint64_t seed) noexcept
{
    return XXH64(data.data(), data.size(), seed);
}

std::uint64_t xxHash64(std::string_view text, std::uint64_t seed) noexcept
{
    return XXH64(text.data(), text.size(), seed);
}

}
