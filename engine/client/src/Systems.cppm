module;

#include <entt/entt.hpp>

export module suffer.client.systems;

import std;

export import suffer.core.math;
export import suffer.core.mathconvert;
export import suffer.core.mathvector;
export import suffer.core.mathmatrix;

export import suffer.renderer.renderview;

export import suffer.simulation.world;
export import suffer.simulation.components;

export namespace suffer::client {

void updateCameras(simulation::World& world, float aspectRatio)
{
    auto view = world.getRegistry().view<
        const simulation::WorldTransformComponent,
        simulation::CameraComponent,
        simulation::CameraMatricesComponent>();

    for (const auto entity : view)
    {
        auto [worldTransform, camera, cameraMatrices] = view.get<
            const simulation::WorldTransformComponent,
            simulation::CameraComponent,
            simulation::CameraMatricesComponent>(entity);

        camera.aspectRatio = aspectRatio;

        const math::mat worldMat = math::loadFloat4x4(&worldTransform.transform);
        const math::vec position = worldMat.r[3];
        const math::vec forward = math::vec3Normalize(math::vec3TransformNormal(math::Forward, worldMat));
        const math::vec up = math::vec3Normalize(math::vec3TransformNormal(math::Up, worldMat));

        const math::mat viewMat = math::matLookToRH(position, forward, up);

        math::storeFloat4x4(&cameraMatrices.view, viewMat);

        math::mat projMat;

        if (camera.isOrtho)
        {
            projMat = math::matOrthographicReversedZRH(camera.orthoSize * camera.aspectRatio, camera.orthoSize, camera.nearZ, camera.farZ);
        }
        else
        {
            projMat = math::matPerspectiveReversedZForRH(camera.fovY, camera.aspectRatio, camera.nearZ, camera.farZ);
        }

        math::storeFloat4x4(&cameraMatrices.proj, projMat);
        math::storeFloat4x4(&cameraMatrices.viewProj, viewMat * projMat);
    }
}

std::optional<renderer::RenderView> buildRenderView(const simulation::World& world)
{
    auto view = world.getRegistry().view<
        const simulation::WorldTransformComponent,
        const simulation::CameraComponent,
        const simulation::CameraMatricesComponent>();

    for (const auto entity : view)
    {
        const auto [worldTransform, camera, cameraMatrices] = view.get<
            const simulation::WorldTransformComponent,
            const simulation::CameraComponent,
            const simulation::CameraMatricesComponent>(entity);

        if (!camera.isPrimary)
        {
            continue;
        }

        return renderer::RenderView
        {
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

}
