// decl
#include <suffer/core/StringId.h>

// std
#include <cstdint>
#include <string_view>

// deps
#include <suffer/core/Core.h>

#if SUFFER_ENABLE_DEV_TOOLS
// std
#include <mutex>
#include <shared_mutex>
#include <string>
#include <unordered_map>

// deps
#include <suffer/core/Assert.h>
#endif

namespace suffer::core {

#if SUFFER_ENABLE_DEV_TOOLS

namespace {

struct DebugStringTable
{
    std::shared_mutex mutex;
    std::unordered_map<std::uint64_t, std::string> entries;

    static DebugStringTable& instance()
    {
        static DebugStringTable table{};
        return table;
    }

    void registerString(std::uint64_t hash, std::string_view sv)
    {
        {
            std::shared_lock lock{ mutex };
            if (const auto it = entries.find(hash); it != entries.end())
            {
                SUFFER_ASSERT(it->second == sv,
                    "StringId hash collision: '{}' vs '{}' (0x{:016X})",
                    it->second, sv, hash);
                return;
            }
        }

        std::unique_lock lock{ mutex };
        const auto [it, inserted] = entries.try_emplace(hash, sv);
        if (!inserted)
        {
            SUFFER_ASSERT(it->second == sv,
                "StringId hash collision: '{}' vs '{}' (0x{:016X})",
                it->second, sv, hash);
        }
    }

    [[nodiscard]] std::string_view lookup(std::uint64_t hash)
    {
        std::shared_lock lock{ mutex };
        if (const auto it = entries.find(hash); it != entries.end())
        {
            return it->second;
        }

        return {};
    }
};

}

#endif

StringId StringId::fromRuntime(std::string_view sv)
{
    const std::uint64_t hash = computeHash(sv);

#if SUFFER_ENABLE_DEV_TOOLS
    if (hash != 0)
    {
        DebugStringTable::instance().registerString(hash, sv);
    }
#endif

    return fromHash(hash);
}

std::string_view StringId::debugString() const
{
#if SUFFER_ENABLE_DEV_TOOLS
    if (m_hash != 0)
    {
        return DebugStringTable::instance().lookup(m_hash);
    }
#endif

    return {};
}

}
