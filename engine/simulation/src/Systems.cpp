module;

#include <entt/entt.hpp>

module suffer.simulation.systems;

import suffer.core.math;
import suffer.core.mathconvert;
import suffer.core.mathmatrix;

import suffer.simulation.components;
import suffer.simulation.world;

namespace suffer::simulation {

void updateWorldTransforms(World& world)
{
    auto& registry = world.getRegistry();
    auto view = registry.view<const TransformComponent, WorldTransformComponent>();

    for (auto entity : view)
    {
        auto [transform, worldTransform] = view.get<const TransformComponent, WorldTransformComponent>(entity);

        math::storeFloat4x4(&worldTransform.transform,
            math::matScalingFromVector(math::loadFloat3(&transform.scale)) *
            math::matRotationQuaternion(math::loadFloat4(&transform.rotation)) *
            math::matTranslationFromVector(math::loadFloat3(&transform.position)));
    }
}

}
