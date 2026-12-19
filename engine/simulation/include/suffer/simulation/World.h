#pragma once

#include <entt/entt.hpp>

namespace suffer::simulation {

using Entity = entt::entity;

class World
{
private:
    entt::registry registry;

public:
    Entity create()
    {
        Entity id = registry.create();
        return id;
    }
};

}
