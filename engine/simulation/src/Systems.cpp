// decl
#include <suffer/simulation/Systems.h>

// std
#include <cstdint>

// deps
#include <suffer/core/math/Math.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/simulation/Components.h>
#include <suffer/simulation/World.h>

namespace {

void computeWorldTransform(
    const suffer::simulation::TransformComponent& transform,
    suffer::simulation::WorldTransformComponent& worldTransform) noexcept
{
    namespace math = suffer::math;

    math::storeFloat4x4(&worldTransform.transform,
        math::matScalingFromVector(math::loadFloat3(&transform.scale)) *
        math::matRotationQuaternion(math::loadFloat4(&transform.rotation)) *
        math::matTranslationFromVector(math::loadFloat3(&transform.position)));
}

}

namespace suffer::simulation {

void updateWorldTransforms(World& world)
{
    auto view = world.view<const TransformComponent, WorldTransformComponent>();

    for (const auto entity : view)
    {
        auto [transform, worldTransform] = view.get<const TransformComponent, WorldTransformComponent>(entity);
        computeWorldTransform(transform, worldTransform);
    }
}

void updateWorldTransforms(World& world, core::JobSystem& jobs)
{
    auto group = world.group<>(entt::get<const TransformComponent, WorldTransformComponent>);

    jobs.parallelFor(static_cast<std::uint32_t>(group.size()), 256u, [&group](const suffer::core::ParallelForRange& range)
        {
            for (std::uint32_t i = range.begin; i < range.end; ++i)
            {
                auto [transform, worldTransform] = group.get<const TransformComponent, WorldTransformComponent>(group[i]);
                computeWorldTransform(transform, worldTransform);
            }
        });
}

void snapshotPreviousTransforms(World& world, core::JobSystem& jobs)
{
    auto group = world.group<>(entt::get<const TransformComponent, PreviousTransformComponent>);

    jobs.parallelFor(static_cast<std::uint32_t>(group.size()), 256u, [&group](const suffer::core::ParallelForRange& range)
        {
            for (std::uint32_t i = range.begin; i < range.end; ++i)
            {
                auto [transform, prevTransform] = group.get<const TransformComponent, PreviousTransformComponent>(group[i]);

                prevTransform.position = transform.position;
                prevTransform.rotation = transform.rotation;
                prevTransform.scale = transform.scale;
            }
        });
}

}
