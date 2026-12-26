module;

#include <entt/entity/entity.hpp>

export module suffer.simulation.world;

import suffer.core;

export namespace suffer::simulation {

using Entity = entt::entity;

inline constexpr Entity NullEntity = entt::null;

class World
{
private:
    core::Scope<entt::registry> m_registry;

public:
    World();
    ~World();

    World(const World&) = delete;
    World& operator=(const World&) = delete;
    World(World&&) noexcept;
    World& operator=(World&&) noexcept;

    [[nodiscard]] entt::registry& getRegistry() noexcept;
    [[nodiscard]] const entt::registry& getRegistry() const noexcept;
};

}
