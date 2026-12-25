module;

#include <entt/entt.hpp>

export module suffer.simulation.world;

export namespace suffer::simulation {

using Entity = entt::entity;

inline constexpr Entity NullEntity = entt::null;

class World
{
private:
    entt::registry m_registry;

public:
    [[nodiscard]] entt::registry& getRegistry() noexcept { return m_registry; }
    [[nodiscard]] const entt::registry& getRegistry() const noexcept { return m_registry; }
};

}
