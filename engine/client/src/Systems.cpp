// decl
#include <suffer/client/Systems.h>

// std
#include <cstdint>
#include <optional>

// deps
#include <suffer/core/math/Math.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/simulation/Components.h>
#include <suffer/simulation/World.h>
#include <suffer/renderer/RenderView.h>
#include <suffer/client/Components.h>

namespace suffer::client {

void updateCameras(simulation::World& world, float aspectRatio)
{
    auto view = world.view<
        const simulation::WorldTransformComponent,
        const CameraComponent,
        CameraMatricesComponent>();

    for (const auto entity : view)
    {
        auto [worldTransform, camera, cameraMatrices] = view.get<
            const simulation::WorldTransformComponent,
            CameraComponent,
            CameraMatricesComponent>(entity);

        const math::mat worldMat = math::loadFloat4x4(&worldTransform.transform);
        const math::vec position = worldMat.r[3];
        const math::vec forward = math::vec3Normalize(math::vec3TransformNormal(math::Forward, worldMat));
        const math::vec up = math::vec3Normalize(math::vec3TransformNormal(math::Up, worldMat));

        const math::mat viewMat = math::matLookToRH(position, forward, up);

        math::storeFloat4x4(&cameraMatrices.view, viewMat);

        math::mat projMat;

        if (camera.isOrtho)
        {
            projMat = math::matOrthographicReversedZRH(camera.orthoSize * aspectRatio, camera.orthoSize, camera.nearZ, camera.farZ);
        }
        else
        {
            projMat = math::matPerspectiveReversedZForRH(camera.fovY, aspectRatio, camera.nearZ, camera.farZ);
        }

        math::storeFloat4x4(&cameraMatrices.proj, projMat);
        math::storeFloat4x4(&cameraMatrices.viewProj, viewMat * projMat);
    }
}

std::optional<renderer::RenderView> buildRenderView(const simulation::World& world)
{
    auto view = world.view<
        const simulation::WorldTransformComponent,
        const CameraComponent,
        const CameraMatricesComponent,
        const PrimaryCameraTagComponent>();

    for (const auto entity : view)
    {
        const auto [worldTransform, cameraMatrices] = view.get<
            const simulation::WorldTransformComponent,
            const CameraMatricesComponent>(entity);

        return renderer::RenderView{
            .view = cameraMatrices.view,
            .proj = cameraMatrices.proj,
            .viewProj = cameraMatrices.viewProj,
            .position = math::float3{
                worldTransform.transform._41,
                worldTransform.transform._42,
                worldTransform.transform._43
            }
        };
    }

    return std::nullopt;
}

void updateInterpolatedTransforms(simulation::World& world, float alpha, core::JobSystem& jobs)
{
    const auto group = world.group(entt::get<
        const simulation::TransformComponent,
        const simulation::PreviousTransformComponent,
        InterpolatedTransformComponent>);

    jobs.parallelFor(static_cast<std::uint32_t>(group.size()), 256u, [&group, alpha](const core::ParallelForRange& range)
        {
            for (std::uint32_t i = range.begin; i < range.end; ++i)
            {
                auto [transform, prevTransform, interpolatedTransform] = group.get<
                    const simulation::TransformComponent,
                    const simulation::PreviousTransformComponent,
                    InterpolatedTransformComponent>(group[i]);

                math::vec position = math::vecLerp(
                    math::loadFloat3(&prevTransform.position),
                    math::loadFloat3(&transform.position),
                    alpha);

                math::vec rotation = math::quatSlerp(
                    math::loadFloat4(&prevTransform.rotation),
                    math::loadFloat4(&transform.rotation),
                    alpha);

                math::vec scale = math::vecLerp(
                    math::loadFloat3(&prevTransform.scale),
                    math::loadFloat3(&transform.scale),
                    alpha);

                math::storeFloat3(&interpolatedTransform.position, position);
                math::storeFloat4(&interpolatedTransform.rotation, rotation);
                math::storeFloat3(&interpolatedTransform.scale, scale);

                math::storeFloat4x4(&interpolatedTransform.worldMatrix,
                    math::matScalingFromVector(scale) *
                    math::matRotationQuaternion(rotation) *
                    math::matTranslationFromVector(position));
            }
        });
}

}
