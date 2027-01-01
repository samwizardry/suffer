// decl
#include <suffer/simulation/World.h>

// std
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// deps
#include <suffer/core/Assert.h>
#include <suffer/core/Uuid.h>
#include <suffer/simulation/Components.h>

namespace suffer::simulation {

World::World(core::Uuid uuid)
{
    if (uuid.isValid())
    {
        m_uuid = uuid;
    }
    else
    {
        m_uuid = core::Uuid::generateV7();
    }
}

Entity World::createEntity(std::string_view name, core::Uuid uuid)
{
    if (!uuid.isValid())
    {
        uuid = core::Uuid::generateV7();
    }

    SUFFER_ASSERT(!m_uuidToEntity.contains(uuid));

    if (m_uuidToEntity.contains(uuid))
    {
        return NullEntity;
    }

    auto entity = m_registry.create();

    m_registry.emplace<EntityUuidComponent>(entity, uuid);
    m_uuidToEntity[uuid] = entity;

    if (!name.empty())
    {
        m_registry.emplace<NameComponent>(entity, std::string{ name });
    }

    return entity;
}

Entity World::findByUuid(const core::Uuid& uuid) const
{
    if (uuid.isValid())
    {
        auto it = m_uuidToEntity.find(uuid);
        if (it != m_uuidToEntity.end())
        {
            return it->second;
        }
    }

    return NullEntity;
}

bool World::isValid(Entity entity) const
{
    return entity != NullEntity && m_registry.valid(entity);
}

bool World::isAlive(Entity entity) const
{
    return entity != NullEntity && m_registry.valid(entity) && !m_registry.all_of<DestroyPendingTag>(entity);
}

void World::markForDestroy(Entity entity)
{
    if (!m_registry.valid(entity) || m_registry.all_of<DestroyPendingTag>(entity))
    {
        return;
    }

    m_registry.emplace<DestroyPendingTag>(entity);
    m_destroyQueue.push_back(entity);
}

void World::flushDestroyed()
{
    while (!m_destroyQueue.empty())
    {
        std::vector<Entity> destroyQueue{};
        std::swap(m_destroyQueue, destroyQueue);

        for (const auto entity : destroyQueue)
        {
            if (!m_registry.valid(entity))
            {
                continue;
            }

            if (const auto* uuidComp = m_registry.try_get<const EntityUuidComponent>(entity))
            {
                m_uuidToEntity.erase(uuidComp->uuid);
            }

            m_registry.destroy(entity);
        }
    }
}

}
