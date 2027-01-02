// std
#include <cstdint>
#include <vector>

// deps
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <suffer/client/Components.h>
#include <suffer/client/Systems.h>
#include <suffer/core/math/Math.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/simulation/Components.h>
#include <suffer/simulation/World.h>

TEST_CASE("updateInterpolatedTransforms blends position, rotation, scale and worldMatrix", "[client][Systems]")
{
    using Catch::Approx;
    namespace sim = suffer::simulation;
    namespace cli = suffer::client;
    namespace math = suffer::math;

    constexpr std::uint32_t entityCount = 512;
    sim::World world{};
    std::vector<sim::Entity> entities;
    entities.reserve(entityCount);

    math::float4 prevRot{};
    math::float4 currRot{};
    math::storeFloat4(&prevRot, math::quatIdentity());
    math::storeFloat4(&currRot, math::quatRotationAxis(math::Up, math::toRadians(90.0f)));

    for (std::uint32_t i = 0; i < entityCount; ++i)
    {
        const sim::Entity entity = world.createEntity();
        world.emplace<sim::PreviousTransformComponent>(entity, sim::PreviousTransformComponent{
            .position = math::float3{ 0.0f, 0.0f, 0.0f },
            .rotation = prevRot,
            .scale = math::float3{ 1.0f, 1.0f, 1.0f }
            });
        world.emplace<sim::TransformComponent>(entity, sim::TransformComponent{
            .position = math::float3{ 10.0f, -20.0f, 30.0f },
            .rotation = currRot,
            .scale = math::float3{ 3.0f, 5.0f, 7.0f }
            });
        world.emplace<cli::InterpolatedTransformComponent>(entity);
        entities.push_back(entity);
    }

    auto jobs = suffer::core::JobSystem::create({ .workerCount = 4 });

    // alpha = 0.0f -> exact previous transform
    cli::updateInterpolatedTransforms(world, 0.0f, *jobs);
    {
        const auto& interp = world.get<const cli::InterpolatedTransformComponent>(entities[0]);
        CHECK(interp.position.x == Approx(0.0f).margin(1e-5f));
        CHECK(interp.position.y == Approx(0.0f).margin(1e-5f));
        CHECK(interp.position.z == Approx(0.0f).margin(1e-5f));
        CHECK(interp.scale.x == Approx(1.0f).margin(1e-5f));
    }

    // alpha = 0.5f -> exact midpoint + 45 deg rotation + matching worldMatrix
    cli::updateInterpolatedTransforms(world, 0.5f, *jobs);

    math::float4 expectedMidRot{};
    math::storeFloat4(&expectedMidRot, math::quatRotationAxis(math::Up, math::toRadians(45.0f)));

    math::float4x4 expectedMidMat{};
    math::storeFloat4x4(&expectedMidMat,
        math::matScalingFromVector(math::vecSet(2.0f, 3.0f, 4.0f, 0.0f)) *
        math::matRotationQuaternion(math::loadFloat4(&expectedMidRot)) *
        math::matTranslationFromVector(math::vecSet(5.0f, -10.0f, 15.0f, 0.0f)));

    for (const sim::Entity entity : entities)
    {
        const auto& interp = world.get<const cli::InterpolatedTransformComponent>(entity);
        REQUIRE(interp.position.x == Approx(5.0f).margin(1e-5f));
        REQUIRE(interp.position.y == Approx(-10.0f).margin(1e-5f));
        REQUIRE(interp.position.z == Approx(15.0f).margin(1e-5f));
        REQUIRE(interp.scale.x == Approx(2.0f).margin(1e-5f));
        REQUIRE(interp.scale.y == Approx(3.0f).margin(1e-5f));
        REQUIRE(interp.scale.z == Approx(4.0f).margin(1e-5f));
        REQUIRE(interp.rotation.x == Approx(expectedMidRot.x).margin(1e-5f));
        REQUIRE(interp.rotation.y == Approx(expectedMidRot.y).margin(1e-5f));
        REQUIRE(interp.rotation.z == Approx(expectedMidRot.z).margin(1e-5f));
        REQUIRE(interp.rotation.w == Approx(expectedMidRot.w).margin(1e-5f));

        for (int r = 0; r < 4; ++r)
        {
            for (int c = 0; c < 4; ++c)
            {
                REQUIRE(interp.worldMatrix.m[r][c] == Approx(expectedMidMat.m[r][c]).margin(1e-4f));
            }
        }
    }

    // alpha = 1.0f -> exact current transform
    cli::updateInterpolatedTransforms(world, 1.0f, *jobs);
    {
        const auto& interp = world.get<const cli::InterpolatedTransformComponent>(entities[0]);
        CHECK(interp.position.x == Approx(10.0f).margin(1e-5f));
        CHECK(interp.position.y == Approx(-20.0f).margin(1e-5f));
        CHECK(interp.position.z == Approx(30.0f).margin(1e-5f));
        CHECK(interp.scale.z == Approx(7.0f).margin(1e-5f));
    }
}

TEST_CASE("buildRenderView selects entity with PrimaryCameraTagComponent", "[client][Systems]")
{
    namespace sim = suffer::simulation;
    namespace cli = suffer::client;

    sim::World world{};
    CHECK_FALSE(cli::buildRenderView(world).has_value());

    const sim::Entity secondary = world.createEntity("SecondaryCamera");
    world.emplace<sim::WorldTransformComponent>(secondary);
    world.emplace<cli::CameraComponent>(secondary);
    world.emplace<cli::CameraMatricesComponent>(secondary);
    CHECK_FALSE(cli::buildRenderView(world).has_value());

    const sim::Entity primary = world.createEntity("PrimaryCamera");
    auto& wt = world.emplace<sim::WorldTransformComponent>(primary);
    wt.transform._41 = 1.0f;
    wt.transform._42 = 2.0f;
    wt.transform._43 = 3.0f;
    world.emplace<cli::CameraComponent>(primary);
    world.emplace<cli::CameraMatricesComponent>(primary);
    world.emplace<cli::PrimaryCameraTagComponent>(primary);

    const auto view = cli::buildRenderView(world);
    REQUIRE(view.has_value());
    if (view.has_value())
    {
        CHECK(view->position.x == 1.0f);
        CHECK(view->position.y == 2.0f);
        CHECK(view->position.z == 3.0f);
    }
}
