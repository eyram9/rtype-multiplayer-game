#pragma once

#include "Types.hpp"
#include <functional>
#include <vector>
#include <unordered_map>
#include <typeindex>
#include <memory>
#include <queue>

namespace ecs {

class IEvent {
public:
    virtual ~IEvent() = default;
};

class IEventHandler {
public:
    virtual ~IEventHandler() = default;
    virtual void handleEvent(const IEvent& event) = 0;
};

template<typename EventType>
class EventHandler : public IEventHandler {
private:
    std::function<void(const EventType&)> _handler;

public:
    EventHandler(std::function<void(const EventType&)> handler)
        : _handler(std::move(handler)) {}

    void handleEvent(const IEvent& event) override {
        const EventType& typedEvent = static_cast<const EventType&>(event);
        _handler(typedEvent);
    }
};

class EventSubscription {
private:
    std::type_index _eventType;
    size_t _handlerId;
    class EventBus* _eventBus;

public:
    EventSubscription(std::type_index eventType, size_t handlerId, EventBus* eventBus)
        : _eventType(eventType), _handlerId(handlerId), _eventBus(eventBus) {}

    void unsubscribe();

    bool isValid() const {
        return _eventBus != nullptr;
    }

private:
    friend class EventBus;
    void invalidate() { _eventBus = nullptr; }
};

class EventBus {
private:
    
    std::unordered_map<std::type_index, std::vector<std::pair<size_t, std::unique_ptr<IEventHandler>>>> _handlers;
    
    std::queue<std::unique_ptr<IEvent>> _eventQueue;
    
    size_t _nextHandlerId = 0;
    
    bool _isProcessing = false;

public:
    EventBus() = default;
    ~EventBus() = default;

    EventBus(const EventBus&) = delete;
    EventBus& operator=(const EventBus&) = delete;

    template<typename EventType>
    EventSubscription subscribe(std::function<void(const EventType&)> callback) {
        std::type_index eventTypeIndex(typeid(EventType));
        size_t handlerId = _nextHandlerId++;
        
        auto handler = std::make_unique<EventHandler<EventType>>(std::move(callback));
        _handlers[eventTypeIndex].emplace_back(handlerId, std::move(handler));
        
        return EventSubscription(eventTypeIndex, handlerId, this);
    }

    template<typename EventType, typename T>
    EventSubscription subscribe(T* instance, void (T::*memberFunc)(const EventType&)) {
        auto callback = [instance, memberFunc](const EventType& event) {
            (instance->*memberFunc)(event);
        };
        return subscribe<EventType>(callback);
    }

    void unsubscribe(EventSubscription& subscription) {
        if (!subscription.isValid()) {
            return;
        }

        auto it = _handlers.find(subscription._eventType);
        if (it != _handlers.end()) {
            auto& handlerList = it->second;
            handlerList.erase(
                std::remove_if(handlerList.begin(), handlerList.end(),
                    [&subscription](const auto& pair) {
                        return pair.first == subscription._handlerId;
                    }),
                handlerList.end()
            );
            
            if (handlerList.empty()) {
                _handlers.erase(it);
            }
        }
        
        subscription.invalidate();
    }

    template<typename EventType>
    void publish(const EventType& event) {
        std::type_index eventTypeIndex(typeid(EventType));
        
        auto it = _handlers.find(eventTypeIndex);
        if (it != _handlers.end()) {
            _isProcessing = true;
            
            auto handlersCopy = it->second;
            
            for (const auto& [handlerId, handler] : handlersCopy) {
                if (handler) {
                    handler->handleEvent(event);
                }
            }
            
            _isProcessing = false;
        }
    }

    template<typename EventType>
    void queueEvent(const EventType& event) {
        _eventQueue.push(std::make_unique<EventType>(event));
    }

    template<typename EventType>
    void queueEvent(EventType&& event) {
        _eventQueue.push(std::make_unique<EventType>(std::move(event)));
    }

    void processQueuedEvents() {
        while (!_eventQueue.empty()) {
            auto event = std::move(_eventQueue.front());
            _eventQueue.pop();
            
            std::type_index eventTypeIndex(typeid(*event));
            auto it = _handlers.find(eventTypeIndex);
            if (it != _handlers.end()) {
                _isProcessing = true;
                
                auto handlersCopy = it->second;
                
                for (const auto& [handlerId, handler] : handlersCopy) {
                    if (handler) {
                        handler->handleEvent(*event);
                    }
                }
                
                _isProcessing = false;
            }
        }
    }

    void clear() {
        _handlers.clear();
        
        while (!_eventQueue.empty()) {
            _eventQueue.pop();
        }
        
        _nextHandlerId = 0;
        _isProcessing = false;
    }

    template<typename EventType>
    size_t getSubscriberCount() const {
        std::type_index eventTypeIndex(typeid(EventType));
        auto it = _handlers.find(eventTypeIndex);
        return (it != _handlers.end()) ? it->second.size() : 0;
    }

    template<typename EventType>
    bool hasSubscribers() const {
        return getSubscriberCount<EventType>() > 0;
    }

    size_t getEventTypeCount() const {
        return _handlers.size();
    }

    size_t getQueuedEventCount() const {
        return _eventQueue.size();
    }

    bool isProcessing() const {
        return _isProcessing;
    }

private:
    friend class EventSubscription;
};

inline void EventSubscription::unsubscribe() {
    if (_eventBus) {
        _eventBus->unsubscribe(*this);
    }
}

struct EntityCreatedEvent : public IEvent {
    EntityId entity;
    
    EntityCreatedEvent(EntityId e) : entity(e) {}
};

struct EntityDestroyedEvent : public IEvent {
    EntityId entity;
    
    EntityDestroyedEvent(EntityId e) : entity(e) {}
};

struct CollisionEvent : public IEvent {
    EntityId entityA;
    EntityId entityB;
    float x, y; 
    
    CollisionEvent(EntityId a, EntityId b, float posX, float posY)
        : entityA(a), entityB(b), x(posX), y(posY) {}
};

struct EnemyDestroyedEvent : public IEvent {
    EntityId enemy;
    EntityId destroyer; 
    float x, y; 
    
    EnemyDestroyedEvent(EntityId e, EntityId d, float posX, float posY)
        : enemy(e), destroyer(d), x(posX), y(posY) {}
};

struct PlayerShootEvent : public IEvent {
    EntityId player;
    EntityId bullet;
    bool isSpecial;
    
    PlayerShootEvent(EntityId p, EntityId b, bool special)
        : player(p), bullet(b), isSpecial(special) {}
};

struct PlaySoundEvent : public IEvent {
    std::string soundName;
    float volume;
    bool loop;
    
    PlaySoundEvent(const std::string& name, float vol = 1.0f, bool shouldLoop = false)
        : soundName(name), volume(vol), loop(shouldLoop) {}
};

} 