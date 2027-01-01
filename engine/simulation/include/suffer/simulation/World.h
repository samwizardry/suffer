#pragma once

// std
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <utility> 
#include <vector>

// deps
#include <entt/entt.hpp>
#include <suffer/core/Uuid.h>
#include <suffer/simulation/SimulationTime.h>
#include <suffer/simulation/WorldRng.h>
#include <suffer/simulation/Components.h>

namespace suffer::simulation {

using Entity = entt::entity;

inline constexpr Entity NullEntity = entt::null;

class World
{
private:
    template <typename T>
    static constexpr bool IsManagedComponent =
        std::is_same_v<std::remove_cvref_t<T>, EntityUuidComponent> ||
        std::is_same_v<std::remove_cvref_t<T>, DestroyPendingTag>;

    core::Uuid m_uuid{};
    SimulationTime m_time{};
    WorldRng m_rng{};
    std::unordered_map<core::Uuid, Entity> m_uuidToEntity{};
    std::vector<Entity> m_destroyQueue{};
    entt::registry m_registry;

public:
    explicit World(core::Uuid id = {});
    ~World() = default;

    World(const World&) = delete;
    World& operator=(const World&) = delete;
    World(World&&) = delete;
    World& operator=(World&&) = delete;

    //------------------------------------------------------------------------------
    // Metadata & services
    //------------------------------------------------------------------------------
    [[nodiscard]] const core::Uuid& getId() const noexcept { return m_uuid; }
    [[nodiscard]] SimulationTime& getTime() noexcept { return m_time; }
    [[nodiscard]] const SimulationTime& getTime() const noexcept { return m_time; }
    [[nodiscard]] WorldRng& getRng() noexcept { return m_rng; }
    [[nodiscard]] const WorldRng& getRng() const noexcept { return m_rng; }

    //------------------------------------------------------------------------------
    // Entity lifecycle
    //------------------------------------------------------------------------------
    [[nodiscard]] Entity createEntity(std::string_view name = {}, core::Uuid id = {});
    [[nodiscard]] Entity findByUuid(const core::Uuid& id) const;

    [[nodiscard]] bool isValid(Entity entity) const;
    [[nodiscard]] bool isAlive(Entity entity) const;
    void markForDestroy(Entity entity);
    void flushDestroyed();

    //------------------------------------------------------------------------------
    // Components (safe facade over entt::registry)
    //------------------------------------------------------------------------------
    template <typename T, typename... Args>
    decltype(auto) emplace(Entity entity, Args&&... args)
    {
        static_assert(!IsManagedComponent<T>,
            "EntityUuidComponent and DestroyPendingTag are managed internally by World.");
        return m_registry.emplace<T>(entity, std::forward<Args>(args)...);
    }

    template <typename T, typename... Args>
    decltype(auto) emplaceOrReplace(Entity entity, Args&&... args)
    {
        static_assert(!IsManagedComponent<T>,
            "EntityUuidComponent and DestroyPendingTag are managed internally by World.");
        return m_registry.emplace_or_replace<T>(entity, std::forward<Args>(args)...);
    }

    template <typename... T>
    auto remove(Entity entity)
    {
        static_assert((!IsManagedComponent<T> && ...),
            "EntityUuidComponent and DestroyPendingTag cannot be removed manually.");
        return m_registry.remove<T...>(entity);
    }

    template <typename... T>
    [[nodiscard]] bool has(Entity entity) const
    {
        return m_registry.all_of<T...>(entity);
    }

    template <typename... T>
    [[nodiscard]] bool hasAny(Entity entity) const
    {
        return m_registry.any_of<T...>(entity);
    }

    template <typename... T>
    [[nodiscard]] decltype(auto) get(Entity entity)
    {
        return m_registry.get<T...>(entity);
    }

    template <typename... T>
    [[nodiscard]] decltype(auto) get(Entity entity) const
    {
        return m_registry.get<T...>(entity);
    }

    template <typename... T>
    [[nodiscard]] auto tryGet(Entity entity)
    {
        return m_registry.try_get<T...>(entity);
    }

    template <typename... T>
    [[nodiscard]] auto tryGet(Entity entity) const
    {
        return m_registry.try_get<T...>(entity);
    }

    // Queries
    template <typename Type, typename... Other, typename... Exclude>
    [[nodiscard]] auto view(entt::exclude_t<Exclude...> exclude = entt::exclude_t{})
    {
        return m_registry.view<Type, Other...>(exclude);
    }

    template <typename Type, typename... Other, typename... Exclude>
    [[nodiscard]] auto view(entt::exclude_t<Exclude...> exclude = entt::exclude_t{}) const
    {
        return m_registry.view<Type, Other...>(exclude);
    }

    template <typename... Owned, typename... Get, typename... Exclude>
    [[nodiscard]] auto group(
        entt::get_t<Get...> get = entt::get_t{},
        entt::exclude_t<Exclude...> exclude = entt::exclude_t{})
    {
        return m_registry.group<Owned...>(get, exclude);
    }
};

}
