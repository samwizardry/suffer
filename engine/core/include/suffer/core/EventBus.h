#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <type_traits>
#include <utility>
#include <vector>

#include <suffer/core/Assert.h>
#include <suffer/core/Core.h>

namespace suffer::core {

class EventScope;

using EventTypeId = std::uint32_t;
using SubscriptionId = std::uint32_t;

struct SubscriptionHandle
{
    EventTypeId eventTypeId;
    SubscriptionId subId;
};

template<typename TEvent>
concept QueueableEvent = std::is_trivially_copyable_v<std::remove_cvref_t<TEvent>> && (alignof(std::remove_cvref_t<TEvent>) <= __STDCPP_DEFAULT_NEW_ALIGNMENT__);

class EventTypeIndex
{
private:
    static inline EventTypeId s_counter = 0;

public:
    EventTypeIndex() = delete;

    template<typename TEvent>
    static EventTypeId id() noexcept {
        return idImpl<std::remove_cvref_t<TEvent>>();
    }

private:
    template<typename TEvent>
    static EventTypeId idImpl() noexcept {
        static const EventTypeId value = s_counter++;
        return value;
    }
};

template<typename T>
struct HandlerTraits {};

template<typename TClass, typename TEvent>
struct HandlerTraits<void (TClass::*)(const TEvent&) const> { using EventType = TEvent; };

template<typename TClass, typename TEvent>
struct HandlerTraits<void (TClass::*)(const TEvent&) const noexcept> { using EventType = TEvent; };

template<typename TClass, typename TEvent>
struct HandlerTraits<void (TClass::*)(const TEvent&)> { using EventType = TEvent; };

template<typename TClass, typename TEvent>
struct HandlerTraits<void (TClass::*)(const TEvent&) noexcept> { using EventType = TEvent; };

template<typename TFunc>
struct DeducedEvent {};

template<typename TFunc> requires requires { HandlerTraits<decltype(&TFunc::operator())>::EventType; }
struct DeducedEvent<TFunc>
{
    using Type = HandlerTraits<decltype(&TFunc::operator())>::EventType;
};

template<typename TEvent>
struct DeducedEvent<void (*)(const TEvent&)> { using Type = TEvent; };

template<typename TEvent>
struct DeducedEvent<void (*)(const TEvent&) noexcept> { using Type = TEvent; };

template<typename TFunc>
using DeducedEventT = DeducedEvent<std::decay_t<TFunc>>::Type;

using EventHandler = std::function<void(const void*)>;

class EventBus
{
private:
    friend EventScope;

    struct Subscription
    {
        EventHandler handler{ nullptr };
        SubscriptionId id{ 0 };
        bool active{ false };
    };

    struct PendingSubscription
    {
        Subscription data{};
        EventTypeId eventTypeId{ 0 };
    };

    struct QueuedEventHeader
    {
        EventTypeId eventTypeId;
        std::uint32_t payloadOffset;
        std::uint32_t nextOffset;
    };

    class TriggerGuard
    {
    private:
        EventBus& m_bus;

    public:
        explicit TriggerGuard(EventBus& bus)
            : m_bus{ bus }
        {
            ++m_bus.m_triggerDepth;
        }

        ~TriggerGuard()
        {
            --m_bus.m_triggerDepth;
        }

        TriggerGuard(const TriggerGuard&) = delete;
        TriggerGuard& operator=(const TriggerGuard&) = delete;
        TriggerGuard(TriggerGuard&&) = delete;
        TriggerGuard& operator=(TriggerGuard&&) = delete;
    };

    class DispatchGuard
    {
    private:
        EventBus& m_bus;

    public:
        explicit DispatchGuard(EventBus& bus)
            : m_bus{ bus }
        {
            m_bus.m_isQueueDispatching = true;
        }

        ~DispatchGuard()
        {
            m_bus.m_isQueueDispatching = false;
            m_bus.m_readQueue.clear();
        }

        DispatchGuard(const DispatchGuard&) = delete;
        DispatchGuard& operator=(const DispatchGuard&) = delete;
        DispatchGuard(DispatchGuard&&) = delete;
        DispatchGuard& operator=(DispatchGuard&&) = delete;
    };

private:
    static constexpr std::size_t MaxTriggerDepth = 32;

    std::vector<std::vector<Subscription>> m_subs;
    std::vector<PendingSubscription> m_pendingSubs;

    SubscriptionId m_nextSubId = 1;

    std::size_t m_triggerDepth = 0;
    bool m_hasPendingRemovals = false;

    std::vector<std::byte> m_writeQueue;
    std::vector<std::byte> m_readQueue;

    bool m_isQueueDispatching = false;

public:
    EventBus() = default;
    ~EventBus()
    {
        for (const auto& subs : m_subs)
        {
            SUFFER_ASSERT(subs.empty());
        }

        SUFFER_ASSERT(m_pendingSubs.empty());
        SUFFER_ASSERT(m_triggerDepth == 0);
        SUFFER_ASSERT(!m_hasPendingRemovals);
        SUFFER_ASSERT(!m_isQueueDispatching);
        SUFFER_ASSERT(m_readQueue.empty());
    }

    EventBus(const EventBus&) = delete;
    EventBus& operator=(const EventBus&) = delete;
    EventBus(EventBus&&) = delete;
    EventBus& operator=(EventBus&&) = delete;

    template<typename TEvent>
    void trigger(const TEvent& event)
    {
        triggerRaw(EventTypeIndex::id<TEvent>(), &event);
    }

    template<QueueableEvent TEvent>
    void enqueue(const TEvent& event)
    {
        const std::size_t headerOffset = m_writeQueue.size();
        QueuedEventHeader header{};
        header.eventTypeId = EventTypeIndex::id<TEvent>();
        header.payloadOffset = static_cast<std::uint32_t>(alignUp(headerOffset + sizeof(QueuedEventHeader), alignof(TEvent)));
        header.nextOffset = static_cast<std::uint32_t>(alignUp(header.payloadOffset + sizeof(TEvent), alignof(QueuedEventHeader)));

        m_writeQueue.resize(header.nextOffset);
        std::memcpy(&m_writeQueue[headerOffset], &header, sizeof(QueuedEventHeader));
        std::memcpy(&m_writeQueue[header.payloadOffset], &event, sizeof(TEvent));
    }

    void dispatch()
    {
        if (m_isQueueDispatching)
        {
            SUFFER_ASSERT(false);
            return;
        }

        if (m_writeQueue.empty())
        {
            return;
        }

        const DispatchGuard guard{ *this };
        std::swap(m_writeQueue, m_readQueue);

        std::size_t nextOffset = 0;
        while (nextOffset < m_readQueue.size())
        {
            QueuedEventHeader header{};
            std::memcpy(&header, &m_readQueue[nextOffset], sizeof(QueuedEventHeader));

            nextOffset = header.nextOffset;
            triggerRaw(header.eventTypeId, &m_readQueue[header.payloadOffset]);
        }
    }

private:
    void triggerRaw(EventTypeId eventTypeId, const void* rawEvent)
    {
        if (m_triggerDepth >= MaxTriggerDepth)
        {
            SUFFER_ASSERT(false);
            return;
        }

        if (eventTypeId >= m_subs.size())
        {
            return;
        }

        {
            const TriggerGuard guard{ *this };

            for (const Subscription& sub : m_subs[eventTypeId])
            {
                if (sub.active)
                {
                    sub.handler(rawEvent);
                }
            }
        }

        if (m_triggerDepth == 0)
        {
            flushPending();
        }
    }

    template<typename TEvent, typename TFunc> requires std::invocable<std::decay_t<TFunc>&, const TEvent&>
    [[nodiscard]] SubscriptionHandle subscribe(TFunc&& handler)
    {
        return subscribeImpl<TEvent>(std::forward<TFunc>(handler));
    }

    template<typename TFunc> requires requires { typename DeducedEventT<TFunc>; }
    [[nodiscard]] SubscriptionHandle subscribe(TFunc&& handler)
    {
        using TEvent = DeducedEventT<TFunc>;
        return subscribeImpl<TEvent>(std::forward<TFunc>(handler));
    }

    template<typename TObject, typename TEvent>
    [[nodiscard]] SubscriptionHandle subscribe(TObject* instance, void (TObject::* method)(const TEvent&))
    {
        SUFFER_ASSERT(instance != nullptr && method != nullptr);
        return subscribeImpl<TEvent>([instance, method](const TEvent& event)
            {
                (instance->*method)(event);
            });
    }

    template<typename TObject, typename TEvent>
    [[nodiscard]] SubscriptionHandle subscribe(const TObject* instance, void (TObject::* method)(const TEvent&) const)
    {
        SUFFER_ASSERT(instance != nullptr && method != nullptr);
        return subscribeImpl<TEvent>([instance, method](const TEvent& event)
            {
                (instance->*method)(event);
            });
    }

    template<typename TEvent, typename TFunc>
    [[nodiscard]] SubscriptionHandle subscribeImpl(TFunc&& handler)
    {
        if constexpr (std::is_pointer_v<std::decay_t<TFunc>>)
        {
            SUFFER_ASSERT(handler != nullptr);
        }

        const EventTypeId eventTypeId = EventTypeIndex::id<TEvent>();
        const SubscriptionId subId = m_nextSubId++;

        EventHandler wrapped = [cb = std::forward<TFunc>(handler)](const void* raw) mutable
            {
                cb(*static_cast<const TEvent*>(raw));
            };

        Subscription sub{ .handler = std::move(wrapped), .id = subId, .active = true };

        if (m_triggerDepth > 0)
        {
            m_pendingSubs.push_back(PendingSubscription{ .data = std::move(sub), .eventTypeId = eventTypeId });
        }
        else
        {
            if (eventTypeId >= m_subs.size())
            {
                m_subs.resize(eventTypeId + 1);
            }

            m_subs[eventTypeId].push_back(std::move(sub));
        }

        return SubscriptionHandle{ .eventTypeId = eventTypeId, .subId = subId};
    }

    void unsubscribe(EventTypeId eventTypeId, SubscriptionId subId) noexcept
    {
        if (subId == 0)
        {
            return;
        }

        if (m_triggerDepth > 0)
        {
            if (eventTypeId < m_subs.size())
            {
                for (Subscription& sub : m_subs[eventTypeId])
                {
                    if (sub.id == subId)
                    {
                        sub.active = false;
                        m_hasPendingRemovals = true;
                        return;
                    }
                }
            }

            std::erase_if(m_pendingSubs, [subId](const PendingSubscription& pending)
                {
                    return pending.data.id == subId;
                });

            return;
        }

        if (eventTypeId >= m_subs.size())
        {
            return;
        }

        std::erase_if(m_subs[eventTypeId], [subId](const Subscription& sub)
            {
                return sub.id == subId;
            });
    }

    void flushPending()
    {
        if (m_hasPendingRemovals)
        {
            for (auto& subs : m_subs)
            {
                std::erase_if(subs, [](const Subscription& sub)
                    {
                        return !sub.active;
                    });
            }

            m_hasPendingRemovals = false;
        }

        if (!m_pendingSubs.empty())
        {
            for (PendingSubscription& pending : m_pendingSubs)
            {
                if (pending.eventTypeId >= m_subs.size())
                {
                    m_subs.resize(pending.eventTypeId + 1);
                }
                m_subs[pending.eventTypeId].push_back(std::move(pending.data));
            }

            m_pendingSubs.clear();
        }
    }
};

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
