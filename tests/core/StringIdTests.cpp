// std
#include <format>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

// deps
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/Core.h>
#include <suffer/core/StringId.h>

using suffer::core::StringId;
using namespace suffer::core::literals;

TEST_CASE("StringId compile-time and empty invariants", "[core][StringId]")
{
    constexpr StringId emptyDefault{};
    constexpr StringId emptyLiteral = ""_sid;
    constexpr StringId plantBomb = "plant_bomb"_sid;
    constexpr StringId plantBombCtor{ "plant_bomb" };

    static_assert(!emptyDefault.isValid());
    static_assert(!emptyLiteral.isValid());
    static_assert(emptyDefault == emptyLiteral);
    static_assert(plantBomb.isValid());
    static_assert(plantBomb == plantBombCtor);
    static_assert(plantBomb != "explode"_sid);

    const StringId runtimeEmpty = StringId::fromRuntime("");
    CHECK_FALSE(runtimeEmpty.isValid());
    CHECK(runtimeEmpty == emptyDefault);

    const StringId runtimePlant = StringId::fromRuntime("plant_bomb");
    CHECK(runtimePlant == plantBomb);
    CHECK(StringId::fromHash(plantBomb.value()) == plantBomb);
}

TEST_CASE("StringId works in unordered_map and std::format", "[core][StringId]")
{
    std::unordered_map<StringId, int> weights;
    weights["walk"_sid] = 1;
    weights["run"_sid] = 2;

    CHECK(weights[StringId::fromRuntime("walk")] == 1);
    CHECK(weights[StringId::fromRuntime("run")] == 2);

    const StringId registered = StringId::fromRuntime("bomb_explode_unique");
#if SUFFER_ENABLE_DEV_TOOLS
    CHECK(registered.debugString() == "bomb_explode_unique");
    CHECK(std::format("{}", registered) == "bomb_explode_unique");
#else
    CHECK(registered.debugString().empty());
#endif

    constexpr StringId unregistered = "never_registered_compile_time_id"_sid;
    const std::string formatted = std::format("{}", unregistered);
    CHECK(formatted.starts_with("0x"));
    CHECK(formatted.size() == 18);
}

TEST_CASE("StringId runtime registration is thread-safe", "[core][StringId]")
{
    constexpr int threadCount = 4;
    constexpr int itemsPerThread = 200;

    std::vector<std::thread> threads;
    threads.reserve(threadCount);

    for (int t = 0; t < threadCount; ++t)
    {
        threads.emplace_back([t]()
            {
                for (int i = 0; i < itemsPerThread; ++i)
                {
                    const std::string sharedName = "shared_key_" + std::to_string(i);
                    const std::string uniqueName = "thread_" + std::to_string(t) + "_key_" + std::to_string(i);

                    const StringId sharedId = StringId::fromRuntime(sharedName);
                    const StringId uniqueId = StringId::fromRuntime(uniqueName);

                    REQUIRE(sharedId.isValid());
                    REQUIRE(uniqueId.isValid());
#if SUFFER_ENABLE_DEV_TOOLS
                    REQUIRE(sharedId.debugString() == sharedName);
                    REQUIRE(uniqueId.debugString() == uniqueName);
#endif
                }
            });
    }

    for (auto& thread : threads)
    {
        thread.join();
    }
}
