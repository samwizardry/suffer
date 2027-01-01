#pragma once

// std
#include <array>
#include <bit>
#include <cstdint>
#include <limits>

// deps
#include <suffer/core/Assert.h>

namespace suffer::simulation {

class WorldRng
{
public:
    static constexpr std::uint64_t DefaultSeed = 0x9E3779B97F4A7C15ULL;

private:
    std::array<std::uint64_t, 4> m_state{};

    static constexpr std::uint64_t splitMix64(std::uint64_t& value) noexcept
    {
        value += 0x9E3779B97F4A7C15ULL;
        std::uint64_t z = value;
        z = (z ^ (z >> 30u)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27u)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31u);
    }

public:
    constexpr explicit WorldRng(std::uint64_t seedValue = DefaultSeed) noexcept
    {
        seed(seedValue);
    }

    constexpr void seed(std::uint64_t seedValue) noexcept
    {
        std::uint64_t sm = seedValue;
        for (std::uint64_t& lane : m_state)
        {
            lane = splitMix64(sm);
        }
    }

    [[nodiscard]] constexpr std::uint64_t nextU64() noexcept
    {
        const std::uint64_t result = std::rotl(m_state[1] * 5ULL, 7) * 9ULL;
        const std::uint64_t t = m_state[1] << 17u;

        m_state[2] ^= m_state[0];
        m_state[3] ^= m_state[1];
        m_state[1] ^= m_state[2];
        m_state[0] ^= m_state[3];

        m_state[2] ^= t;
        m_state[3] = std::rotl(m_state[3], 45);

        return result;
    }

    [[nodiscard]] constexpr std::uint32_t nextU32() noexcept
    {
        return static_cast<std::uint32_t>(nextU64() >> 32u);
    }

    // Uniform float in [0.0f, 1.0f)
    [[nodiscard]] constexpr float nextFloat01() noexcept
    {
        constexpr float invTwoPow24 = 1.0f / 16777216.0f;
        return static_cast<float>(nextU32() >> 8u) * invTwoPow24;
    }

    // Uniform integer in [minInclusive, maxInclusive] without modulo bias
    [[nodiscard]] std::int32_t rangeInt(std::int32_t minInclusive, std::int32_t maxInclusive) noexcept
    {
        SUFFER_ASSERT(minInclusive <= maxInclusive);
        if (minInclusive >= maxInclusive)
        {
            return minInclusive;
        }

        const auto min64 = static_cast<std::int64_t>(minInclusive);
        const auto max64 = static_cast<std::int64_t>(maxInclusive);
        const auto range = static_cast<std::uint64_t>(max64 - min64) + 1ULL;

        const std::uint64_t threshold = (std::numeric_limits<std::uint64_t>::max() - range + 1ULL) % range;
        std::uint64_t value = nextU64();
        while (value < threshold)
        {
            value = nextU64();
        }

        const std::uint64_t offset = value % range;
        return static_cast<std::int32_t>(min64 + static_cast<std::int64_t>(offset));
    }

    // Uniform float in [minInclusive, maxExclusive)
    [[nodiscard]] float rangeFloat(float minInclusive, float maxExclusive) noexcept
    {
        SUFFER_ASSERT(minInclusive <= maxExclusive);
        if (minInclusive >= maxExclusive)
        {
            return minInclusive;
        }

        return minInclusive + ((maxExclusive - minInclusive) * nextFloat01());
    }

    [[nodiscard]] constexpr bool chance(float probability) noexcept
    {
        if (probability <= 0.0f)
        {
            return false;
        }
        if (probability >= 1.0f)
        {
            return true;
        }

        return nextFloat01() < probability;
    }

    [[nodiscard]] constexpr const std::array<std::uint64_t, 4>& state() const noexcept { return m_state; }

    [[nodiscard]] constexpr bool operator==(const WorldRng&) const noexcept = default;
};

}
