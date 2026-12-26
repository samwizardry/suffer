// decl
#include <suffer/simulation/Systems.h>

// deps
#include <suffer/core/math/Math.h>
#include <suffer/simulation/World.h>
#include <suffer/simulation/Components.h>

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

} // namespace suffer::simulation
