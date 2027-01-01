// std
#include <cstdint>
#include <vector>

// deps
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <suffer/core/math/Math.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/simulation/Components.h>
#include <suffer/simulation/Systems.h>
#include <suffer/simulation/World.h>

TEST_CASE("updateWorldTransforms matches identically between single-thread and JobSystem", "[simulation][Systems]")
{
    using Catch::Approx;
    namespace sim = suffer::simulation;
    namespace math = suffer::math;

    constexpr std::uint32_t entityCount = 1024;

    sim::World singleWorld{};
    sim::World parallelWorld{};
    std::vector<sim::Entity> singleEntities;
    std::vector<sim::Entity> parallelEntities;
    singleEntities.reserve(entityCount);
    parallelEntities.reserve(entityCount);

    for (std::uint32_t i = 0; i < entityCount; ++i)
    {
        const float f = static_cast<float>(i);
        sim::TransformComponent tr{};
        tr.position = math::float3{ f * 0.5f, -f * 0.25f, f * 0.1f };
        tr.scale = math::float3{ 1.0f + (f * 0.001f), 2.0f, 0.5f };
        math::storeFloat4(&tr.rotation, math::quatRotationRollPitchYaw(f * 0.01f, f * 0.02f, 0.0f));

        const sim::Entity e1 = singleWorld.createEntity();
        singleWorld.emplace<sim::TransformComponent>(e1, tr);
        singleWorld.emplace<sim::WorldTransformComponent>(e1);
        singleEntities.push_back(e1);

        const sim::Entity e2 = parallelWorld.createEntity();
        parallelWorld.emplace<sim::TransformComponent>(e2, tr);
        parallelWorld.emplace<sim::WorldTransformComponent>(e2);
        parallelEntities.push_back(e2);
    }

    sim::updateWorldTransforms(singleWorld);

    auto jobs = suffer::core::JobSystem::create({ .workerCount = 16 });
    sim::updateWorldTransforms(parallelWorld, *jobs);

    for (std::uint32_t i = 0; i < entityCount; ++i)
    {
        const auto& m1 = singleWorld.get<sim::WorldTransformComponent>(singleEntities[i]).transform;
        const auto& m2 = parallelWorld.get<sim::WorldTransformComponent>(parallelEntities[i]).transform;

        for (int r = 0; r < 4; ++r)
        {
            for (int c = 0; c < 4; ++c)
            {
                REQUIRE(m1.m[r][c] == Approx(m2.m[r][c]).margin(1e-6f));
            }
        }
    }
}

TEST_CASE("snapshotPreviousTransforms copies TransformComponent into PreviousTransformComponent", "[simulation][Systems]")
{
    namespace sim = suffer::simulation;
    namespace math = suffer::math;

    constexpr std::uint32_t dynamicCount = 512;
    sim::World world{};

    std::vector<sim::Entity> dynamicEntities;
    dynamicEntities.reserve(dynamicCount);

    for (std::uint32_t i = 0; i < dynamicCount; ++i)
    {
        const float f = static_cast<float>(i);
        sim::TransformComponent tr{};
        tr.position = math::float3{ f, -f * 0.5f, f * 2.0f };
        tr.rotation = math::float4{ 0.0f, 0.0f, 0.0f, 1.0f };
        tr.scale = math::float3{ 1.0f + f, 2.0f, 0.5f };

        const sim::Entity entity = world.createEntity();
        world.emplace<sim::TransformComponent>(entity, tr);
        world.emplace<sim::PreviousTransformComponent>(entity);
        dynamicEntities.push_back(entity);
    }

    // Static entity without PreviousTransformComponent should be safely ignored
    const sim::Entity staticEntity = world.createEntity("StaticWall");
    world.emplace<sim::TransformComponent>(staticEntity, sim::TransformComponent{
        .position = math::float3{ 10.0f, 20.0f, 30.0f }
        });

    auto jobs = suffer::core::JobSystem::create({ .workerCount = 4 });
    sim::snapshotPreviousTransforms(world, *jobs);

    for (std::uint32_t i = 0; i < dynamicCount; ++i)
    {
        const auto& curr = world.get<const sim::TransformComponent>(dynamicEntities[i]);
        const auto& prev = world.get<const sim::PreviousTransformComponent>(dynamicEntities[i]);

        REQUIRE(prev.position.x == curr.position.x);
        REQUIRE(prev.position.y == curr.position.y);
        REQUIRE(prev.position.z == curr.position.z);
        REQUIRE(prev.rotation.x == curr.rotation.x);
        REQUIRE(prev.rotation.y == curr.rotation.y);
        REQUIRE(prev.rotation.z == curr.rotation.z);
        REQUIRE(prev.rotation.w == curr.rotation.w);
        REQUIRE(prev.scale.x == curr.scale.x);
        REQUIRE(prev.scale.y == curr.scale.y);
        REQUIRE(prev.scale.z == curr.scale.z);
    }

    CHECK_FALSE(world.has<sim::PreviousTransformComponent>(staticEntity));
}
