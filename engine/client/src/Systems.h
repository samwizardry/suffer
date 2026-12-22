#pragma once

// std
#include <optional>

// deps
#include <suffer/simulation/World.h>
#include <suffer/renderer/RenderView.h>

namespace suffer::client {

void updateCameras(simulation::World& world, float aspectRatio);

[[nodiscard]] std::optional<renderer::RenderView> buildRenderView(const simulation::World& world);

}
