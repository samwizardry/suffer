#pragma once

// deps
#include <suffer/core/events/EventBus.h>
#include <suffer/core/threading/JobSystem.h>
#include <suffer/platform/IPlatform.h>
#include <suffer/platform/IWindow.h>
#include <suffer/simulation/World.h>

namespace suffer::client {

struct ClientContext
{
    core::EventBus& eventBus;
    core::JobSystem& jobs;
    platform::IPlatform& platform;
    platform::IWindow& window;
    simulation::World& world;
};

}
