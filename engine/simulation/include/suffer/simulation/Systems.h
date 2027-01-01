#pragma once

// deps
#include <suffer/core/threading/JobSystem.h>
#include <suffer/simulation/World.h>

namespace suffer::simulation {

void updateWorldTransforms(World& world);
void updateWorldTransforms(World& world, core::JobSystem& jobs);
void snapshotPreviousTransforms(World& world, core::JobSystem& jobs);

}
