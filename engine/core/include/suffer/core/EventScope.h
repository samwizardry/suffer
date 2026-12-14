#pragma once

// std
#include <cassert>
#include <concepts>
#include <type_traits>
#include <utility>
#include <vector>

// target
#include "EventBus.h"

namespace suffer::core {

// Удалять нужно самым первым. Добавить EventScope последним полем
// или явно удалить в деструкторе самым первым.
class EventScope
{
private:
    EventBus* m_bus;
    std::vector<SubscriptionHandle> m_handles;

public:
    explicit EventScope(EventBus& bus)
        : m_bus{ &bus }
    {
    }

    ~EventScope()
    {
        reset();
    }

    EventScope(const EventScope&) = delete;
    EventScope& operator=(const EventScope&) = delete;

    EventScope(EventScope&& other) = delete;
    EventScope& operator=(EventScope&& other) = delete;

    template<typename TEvent, typename TFunc> requires std::invocable<std::decay_t<TFunc>&, const TEvent&>
    void subscribe(TFunc&& handler)
    {
        m_handles.push_back(m_bus->subscribe<TEvent>(std::forward<TFunc>(handler)));
    }

    template<typename TFunc> requires requires { typename DeducedEventT<TFunc>; }
    void subscribe(TFunc&& handler)
    {
        m_handles.push_back(m_bus->subscribe(std::forward<TFunc>(handler)));
    }

    template<typename TObject, typename TEvent>
    void subscribe(TObject* instance, void (TObject::* method)(const TEvent&))
    {
        m_handles.push_back(m_bus->subscribe(instance, method));
    }

    template<typename TObject, typename TEvent>
    void subscribe(const TObject* instance, void (TObject::* method)(const TEvent&) const)
    {
        m_handles.push_back(m_bus->subscribe(instance, method));
    }

    template<typename TEvent>
    void trigger(const TEvent& event)
    {
        m_bus->trigger(event);
    }

    template<QueueableEvent TEvent>
    void enqueue(const TEvent& event)
    {
        m_bus->enqueue(event);
    }

    void reset() noexcept
    {
        // get by value 8 bytes struct
        for (const SubscriptionHandle handle : m_handles)
        {
            m_bus->unsubscribe(handle.eventTypeId, handle.subId);
        }
        m_handles.clear();
    }
};

}
