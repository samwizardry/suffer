#pragma once

// deps
#include <suffer/core/events/EventBus.h>
#include <suffer/core/threading/JobSystem.h>

namespace suffer::simulation {

struct SimulationContext
{
    core::EventBus& eventBus;
    core::JobSystem& jobs;
};

}
