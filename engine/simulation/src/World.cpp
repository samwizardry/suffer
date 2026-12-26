#include <suffer/simulation/World.h>

#include <entt/entt.hpp>

#include <suffer/core/Core.h>

namespace suffer::simulation {

World::World()
    : m_registry{ core::createScope<entt::registry>() }
{
}

World::~World() = default;
World::World(World&&) noexcept = default;
World& World::operator=(World&&) noexcept = default;

entt::registry& World::getRegistry() noexcept
{
    return *m_registry;
}

const entt::registry& World::getRegistry() const noexcept
{
    return *m_registry;
}

} // namespace suffer::simulation
