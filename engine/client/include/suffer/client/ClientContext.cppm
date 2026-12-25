export module suffer.client.clientcontext;

export import suffer.core.eventbus;

export import suffer.platform;
export import suffer.platform.window;

export import suffer.simulation.world;

export namespace suffer::client {

struct ClientContext
{
    core::EventBus& eventBus;
    platform::IPlatform& platform;
    platform::IWindow& window;
    simulation::World& world;
};

}
