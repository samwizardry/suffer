#pragma once

#include <entt/entt.hpp>

namespace suffer::simulation {

using Entity = entt::entity;

class World
{
private:
    entt::registry m_registry;

public:
    Entity create()
    {
        Entity id = m_registry.create();
        return id;
    }
};

}
