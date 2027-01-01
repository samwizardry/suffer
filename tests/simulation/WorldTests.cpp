// std
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

// deps
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <entt/entt.hpp>
#include <suffer/core/Uuid.h>
#include <suffer/core/events/EventBus.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/simulation/Components.h>
#include <suffer/simulation/ISimulation.h>
#include <suffer/simulation/ServerHost.h>
#include <suffer/simulation/SimulationContext.h>
#include <suffer/simulation/SimulationTime.h>
#include <suffer/simulation/World.h>
#include <suffer/simulation/WorldRng.h>

namespace {

struct TestTag {};

struct HealthComponent
{
    std::int32_t hp{ 100 };
};

class HeadlessTestSimulation final : public suffer::simulation::ISimulation
{
private:
    suffer::simulation::World m_world{};
    bool m_initResult{ true };
    std::uint64_t m_stopOnTick{ 0 };
    suffer::simulation::ServerHost* m_host{ nullptr };

public:
    std::uint32_t initCount{ 0 };
    std::uint32_t shutdownCount{ 0 };
    std::vector<suffer::simulation::SimulationTime> recordedTimes;
    suffer::simulation::Entity spawnedEntity{ suffer::simulation::NullEntity };

    explicit HeadlessTestSimulation(bool initResult = true, std::uint64_t stopOnTick = 0)
        : m_initResult{ initResult }
        , m_stopOnTick{ stopOnTick }
    {
    }

    void attachHost(suffer::simulation::ServerHost* host) noexcept { m_host = host; }

    [[nodiscard]] bool onInit([[maybe_unused]] suffer::simulation::SimulationContext& context) override
    {
        ++initCount;
        return m_initResult;
    }

    void fixedUpdate(const suffer::simulation::SimulationTime& time) override
    {
        REQUIRE(m_world.getTime().tick == time.tick);
        REQUIRE(m_world.getTime().fixedDt == time.fixedDt);
        recordedTimes.push_back(time);

        if (time.tick == 1)
        {
            spawnedEntity = m_world.createEntity("Bomb");
        }
        else if (time.tick == 2 && m_world.isAlive(spawnedEntity))
        {
            m_world.markForDestroy(spawnedEntity);
        }

        m_world.flushDestroyed();

        if (m_stopOnTick != 0 && time.tick >= m_stopOnTick && m_host != nullptr)
        {
            m_host->requestStop();
        }
    }

    void onShutdown() override
    {
        ++shutdownCount;
    }

    [[nodiscard]] suffer::simulation::World& getWorld() noexcept override { return m_world; }
    [[nodiscard]] const suffer::simulation::World& getWorld() const noexcept override { return m_world; }
};

}

TEST_CASE("World generates valid ID and preserves explicit ID", "[simulation][World]")
{
    namespace sim = suffer::simulation;

    const sim::World autoWorld{};
    CHECK(autoWorld.getId().isValid());

    const auto explicitId = suffer::core::Uuid::generateV4();
    const sim::World namedWorld{ explicitId };
    CHECK(namedWorld.getId() == explicitId);
}

TEST_CASE("World createEntity manages UUID and optional NameComponent", "[simulation][World]")
{
    namespace sim = suffer::simulation;

    sim::World world{};

    const sim::Entity unnamed = world.createEntity();
    REQUIRE(world.isValid(unnamed));
    REQUIRE(world.isAlive(unnamed));
    REQUIRE(world.has<sim::EntityUuidComponent>(unnamed));
    CHECK_FALSE(world.has<sim::NameComponent>(unnamed));

    const auto unnamedUuid = world.get<const sim::EntityUuidComponent>(unnamed).uuid;
    CHECK(unnamedUuid.isValid());
    CHECK(world.findByUuid(unnamedUuid) == unnamed);

    const auto explicitUuid = suffer::core::Uuid::generateV4();
    const sim::Entity player = world.createEntity("Player1", explicitUuid);
    REQUIRE(world.isAlive(player));
    REQUIRE(world.has<sim::NameComponent>(player));
    CHECK(world.get<const sim::NameComponent>(player).name == "Player1");
    CHECK(world.get<const sim::EntityUuidComponent>(player).uuid == explicitUuid);
    CHECK(world.findByUuid(explicitUuid) == player);

    CHECK(world.findByUuid(suffer::core::Uuid{}) == sim::NullEntity);
    CHECK(world.findByUuid(suffer::core::Uuid::generateV4()) == sim::NullEntity);
}

TEST_CASE("World component facade forwards EnTT operations cleanly", "[simulation][World]")
{
    namespace sim = suffer::simulation;

    sim::World world{};
    const sim::Entity e1 = world.createEntity("E1");
    const sim::Entity e2 = world.createEntity("E2");

    auto& hp1 = world.emplace<HealthComponent>(e1, 50);
    CHECK(hp1.hp == 50);
    world.emplace<TestTag>(e1);

    world.emplace<HealthComponent>(e2, 80);

    CHECK(world.has<HealthComponent, TestTag>(e1));
    CHECK(world.hasAny<TestTag, sim::TransformComponent>(e1));
    CHECK_FALSE(world.has<TestTag>(e2));

    world.emplaceOrReplace<HealthComponent>(e1, 120);
    CHECK(world.get<HealthComponent>(e1).hp == 120);

    const sim::World& constWorld = world;
    const auto* hpPtr = constWorld.tryGet<HealthComponent>(e1);
    REQUIRE(hpPtr != nullptr);
    CHECK(hpPtr->hp == 120);
    CHECK(constWorld.tryGet<sim::TransformComponent>(e1) == nullptr);

    // View with exclude
    auto withoutTag = constWorld.view<const HealthComponent>(entt::exclude<TestTag>);
    std::uint32_t count = 0;
    for (const sim::Entity entity : withoutTag)
    {
        CHECK(entity == e2);
        ++count;
    }
    CHECK(count == 1u);

    CHECK(world.remove<TestTag>(e1) == 1u);
    CHECK_FALSE(world.has<TestTag>(e1));
}

TEST_CASE("World deferred destruction via markForDestroy and flushDestroyed", "[simulation][World]")
{
    namespace sim = suffer::simulation;

    sim::World world{};
    const sim::Entity doomed = world.createEntity("Doomed");
    const sim::Entity survivor = world.createEntity("Survivor");
    const auto doomedUuid = world.get<const sim::EntityUuidComponent>(doomed).uuid;

    REQUIRE(world.isValid(doomed));
    REQUIRE(world.isAlive(doomed));

    world.markForDestroy(doomed);
    world.markForDestroy(doomed); // idempotent duplicate call
    world.markForDestroy(sim::NullEntity);

    // Still exists in registry until flushDestroyed(), but no longer alive
    CHECK(world.isValid(doomed));
    CHECK_FALSE(world.isAlive(doomed));
    CHECK(world.has<sim::DestroyPendingTag>(doomed));

    world.flushDestroyed();

    CHECK_FALSE(world.isValid(doomed));
    CHECK_FALSE(world.isAlive(doomed));
    CHECK(world.findByUuid(doomedUuid) == sim::NullEntity);

    CHECK(world.isValid(survivor));
    CHECK(world.isAlive(survivor));

    // Repeated flush on empty queue is safe
    world.flushDestroyed();
    CHECK(world.isAlive(survivor));
}

TEST_CASE("WorldRng is deterministic and respects bounds", "[simulation][WorldRng]")
{
    using suffer::simulation::WorldRng;

    WorldRng rngA{ 123456789ULL };
    WorldRng rngB{ 123456789ULL };
    WorldRng rngOther{ 987654321ULL };

    CHECK(rngA == rngB);
    CHECK_FALSE(rngA == rngOther);

    bool anyDifference = false;
    for (int i = 0; i < 64; ++i)
    {
        const std::uint64_t a = rngA.nextU64();
        const std::uint64_t b = rngB.nextU64();
        const std::uint64_t c = rngOther.nextU64();
        REQUIRE(a == b);
        if (a != c)
        {
            anyDifference = true;
        }
    }
    CHECK(anyDifference);

    // Seed 0 must still initialize to a non-zero valid state
    WorldRng zeroSeed{ 0ULL };
    CHECK(zeroSeed.nextU64() != zeroSeed.nextU64());

    // Float range [0.0f, 1.0f)
    for (int i = 0; i < 4096; ++i)
    {
        const float f = rngA.nextFloat01();
        REQUIRE(f >= 0.0f);
        REQUIRE(f < 1.0f);
    }

    // Integer range with negatives and degenerate min == max
    bool sawMin = false;
    bool sawMax = false;
    for (int i = 0; i < 1000; ++i)
    {
        const std::int32_t v = rngA.rangeInt(-3, 3);
        REQUIRE(v >= -3);
        REQUIRE(v <= 3);
        sawMin = sawMin || (v == -3);
        sawMax = sawMax || (v == 3);
    }
    CHECK(sawMin);
    CHECK(sawMax);
    CHECK(rngA.rangeInt(42, 42) == 42);

    // Full int32_t range without overflow
    const std::int32_t firstFull = rngA.rangeInt(
        std::numeric_limits<std::int32_t>::min(),
        std::numeric_limits<std::int32_t>::max());
    bool sawDistinct = false;
    for (int i = 0; i < 16; ++i)
    {
        const std::int32_t v = rngA.rangeInt(
            std::numeric_limits<std::int32_t>::min(),
            std::numeric_limits<std::int32_t>::max());
        if (v != firstFull)
        {
            sawDistinct = true;
        }
    }
    CHECK(sawDistinct);

    // Float range and chance boundaries
    for (int i = 0; i < 256; ++i)
    {
        const float v = rngA.rangeFloat(-5.0f, 5.0f);
        REQUIRE(v >= -5.0f);
        REQUIRE(v < 5.0f);
        CHECK_FALSE(rngA.chance(0.0f));
        CHECK(rngA.chance(1.0f));
    }
}

TEST_CASE("ServerHost drives ISimulation lifecycle headlessly", "[simulation][ServerHost]")
{
    using Catch::Approx;
    namespace sim = suffer::simulation;

    suffer::core::EventBus eventBus{};
    auto jobs = suffer::core::JobSystem::create({ .workerCount = 2 });
    sim::SimulationContext ctx{ .eventBus = eventBus, .jobs = *jobs };

    SECTION("Runs exact maxTicks with monotonic SimulationTime and flushes destroyed entities")
    {
        HeadlessTestSimulation simObj{};
        sim::ServerHost host{ simObj };

        const int exitCode = host.run(ctx, { .fixedDt = 0.001, .maxTicks = 5 });

        CHECK(exitCode == 0);
        CHECK(simObj.initCount == 1u);
        CHECK(simObj.shutdownCount == 1u);
        REQUIRE(simObj.recordedTimes.size() == 5u);

        for (std::uint64_t i = 0; i < 5; ++i)
        {
            CHECK(simObj.recordedTimes[i].tick == i + 1);
            CHECK(simObj.recordedTimes[i].fixedDt == Approx(0.001));
            CHECK(simObj.recordedTimes[i].totalSeconds == Approx(static_cast<double>(i + 1) * 0.001));
        }

        CHECK_FALSE(simObj.getWorld().isValid(simObj.spawnedEntity));
    }

    SECTION("Stops early on requestStop")
    {
        HeadlessTestSimulation simObj{ true, 3 };
        sim::ServerHost host{ simObj };
        simObj.attachHost(&host);

        const int exitCode = host.run(ctx, { .fixedDt = 0.001, .maxTicks = 100 });

        CHECK(exitCode == 0);
        CHECK(simObj.initCount == 1u);
        CHECK(simObj.shutdownCount == 1u);
        CHECK(simObj.recordedTimes.size() == 3u);
    }

    SECTION("Aborts cleanly when onInit fails without calling fixedUpdate or onShutdown")
    {
        HeadlessTestSimulation simObj{ false };
        sim::ServerHost host{ simObj };

        const int exitCode = host.run(ctx, { .fixedDt = 0.001, .maxTicks = 5 });

        CHECK(exitCode == 1);
        CHECK(simObj.initCount == 1u);
        CHECK(simObj.shutdownCount == 0u);
        CHECK(simObj.recordedTimes.empty());
    }
}
