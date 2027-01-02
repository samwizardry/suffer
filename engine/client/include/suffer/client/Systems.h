#pragma once

// std
#include <optional>

// deps
#include <suffer/core/threading/JobSystem.h>
#include <suffer/renderer/RenderView.h>
#include <suffer/simulation/World.h>

namespace suffer::client {

void updateCameras(simulation::World& world, float aspectRatio);
[[nodiscard]] std::optional<renderer::RenderView> buildRenderView(const simulation::World& world);

void updateInterpolatedTransforms(simulation::World& world, float alpha, core::JobSystem& jobs);

}
