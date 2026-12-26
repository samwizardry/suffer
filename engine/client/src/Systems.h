#pragma once

#include <optional>

#include <suffer/renderer/RenderView.h>
#include <suffer/simulation/World.h>

namespace suffer::client {

void updateCameras(simulation::World& world, float aspectRatio);
[[nodiscard]] std::optional<renderer::RenderView> buildRenderView(const simulation::World& world);

} // namespace suffer::client
