#pragma once

#include "Types.hpp"
#include "Component.hpp"
#include "System.hpp"
#include <vector>
#include <set>
#include <memory>
#include <algorithm>
#include <functional>

namespace ecs {

template<typename... Components>
class View {
private:
    ComponentManager* _componentManager;
    std::vector<EntityId> _entities;

public:
    View(ComponentManager* componentManager, const std::vector<EntityId>& entities)
        : _componentManager(componentManager), _entities(entities) {}

    class Iterator {
    private:
        const View* _view;
        size_t _index;

    public:
        Iterator(const View* view, size_t index) : _view(view), _index(index) {}

        EntityId operator*() const {
            return _view->_entities[_index];
        }

        Iterator& operator++() {
            ++_index;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return _index != other._index;
        }

        std::tuple<Components*...> getComponents() const {
            EntityId entity = _view->_entities[_index];
            return std::make_tuple(_view->_componentManager->getComponent<Components>(entity)...);
        }
    };

    Iterator begin() const {
        return Iterator(this, 0);
    }

    Iterator end() const {
        return Iterator(this, _entities.size());
    }

    size_t size() const {
        return _entities.size();
    }

    bool empty() const {
        return _entities.empty();
    }

    template<typename Func>
    void forEach(Func&& func) {
        for (EntityId entity : _entities) {
            auto components = std::make_tuple(_componentManager->getComponent<Components>(entity)...);
            func(entity, components);
        }
    }
};

class Registry {
private:
    ComponentManager _componentManager;
    std::vector<std::unique_ptr<ISystem>> _systems;
    
    EntityId _nextEntityId = 1; 
    std::set<EntityId> _activeEntities;
    
    std::set<EntityId> _entitiesToDestroy;
    bool _isIterating = false;

public:
    Registry() = default;
    ~Registry() = default;

    Registry(const Registry&) = delete;
    Registry& operator=(const Registry&) = delete;

    EntityId createEntity() {
        EntityId entity = _nextEntityId++;
        _activeEntities.insert(entity);
        return entity;
    }

    void markForDestruction(EntityId entity) {
        if (_activeEntities.find(entity) != _activeEntities.end()) {
            _entitiesToDestroy.insert(entity);
        }
    }

    void destroyEntity(EntityId entity) {
        if (_activeEntities.find(entity) != _activeEntities.end()) {
            _componentManager.removeAllComponents(entity);
            _activeEntities.erase(entity);
            _entitiesToDestroy.erase(entity); 
        }
    }

    void flushDestructions() {
        for (EntityId entity : _entitiesToDestroy) {
            if (_activeEntities.find(entity) != _activeEntities.end()) {
                _componentManager.removeAllComponents(entity);
                _activeEntities.erase(entity);
            }
        }
        _entitiesToDestroy.clear();
    }

    bool isEntityValid(EntityId entity) const {
        return _activeEntities.find(entity) != _activeEntities.end() &&
               _entitiesToDestroy.find(entity) == _entitiesToDestroy.end();
    }

    std::vector<EntityId> getAllEntities() const {
        std::vector<EntityId> entities;
        entities.reserve(_activeEntities.size());
        for (EntityId entity : _activeEntities) {
            
            if (_entitiesToDestroy.find(entity) == _entitiesToDestroy.end()) {
                entities.push_back(entity);
            }
        }
        return entities;
    }

    size_t getEntityCount() const {
        return _activeEntities.size() - _entitiesToDestroy.size();
    }

    template<typename T>
    void addComponent(EntityId entity, const T& component) {
        if (isEntityValid(entity)) {
            _componentManager.addComponent(entity, component);
        }
    }

    template<typename T>
    void addComponent(EntityId entity, T&& component) {
        if (isEntityValid(entity)) {
            _componentManager.addComponent(entity, std::move(component));
        }
    }

    template<typename T>
    T* getComponent(EntityId entity) {
        if (isEntityValid(entity)) {
            return _componentManager.getComponent<T>(entity);
        }
        return nullptr;
    }

    template<typename T>
    const T* getComponent(EntityId entity) const {
        if (isEntityValid(entity)) {
            return _componentManager.getComponent<T>(entity);
        }
        return nullptr;
    }

    template<typename T>
    bool hasComponent(EntityId entity) const {
        if (isEntityValid(entity)) {
            return _componentManager.hasComponent<T>(entity);
        }
        return false;
    }

    template<typename T>
    void removeComponent(EntityId entity) {
        if (isEntityValid(entity)) {
            _componentManager.removeComponent<T>(entity);
        }
    }

    template<typename... Components>
    View<Components...> view() {
        std::vector<EntityId> matchingEntities;
        
        for (EntityId entity : _activeEntities) {
            
            if (_entitiesToDestroy.find(entity) != _entitiesToDestroy.end()) {
                continue;
            }
            
            if ((_componentManager.hasComponent<Components>(entity) && ...)) {
                matchingEntities.push_back(entity);
            }
        }
        
        return View<Components...>(&_componentManager, matchingEntities);
    }

    template<typename... Components, typename Func>
    void forEach(Func&& func) {
        _isIterating = true;
        
        for (EntityId entity : _activeEntities) {
            
            if (_entitiesToDestroy.find(entity) != _entitiesToDestroy.end()) {
                continue;
            }
            
            if ((_componentManager.hasComponent<Components>(entity) && ...)) {
                auto components = std::make_tuple(_componentManager.getComponent<Components>(entity)...);
                func(entity, components);
            }
        }
        
        _isIterating = false;
    }

    void addSystem(std::unique_ptr<ISystem> system) {
        _systems.push_back(std::move(system));
    }

    template<typename T, typename... Args>
    T& addSystem(Args&&... args) {
        auto system = std::make_unique<T>(std::forward<Args>(args)...);
        T* systemPtr = system.get();
        _systems.push_back(std::move(system));
        return *systemPtr;
    }

    template<typename T>
    T* getSystem() {
        for (auto& system : _systems) {
            T* castedSystem = dynamic_cast<T*>(system.get());
            if (castedSystem) {
                return castedSystem;
            }
        }
        return nullptr;
    }

    void updateSystems(float deltaTime) {
        _isIterating = true;
        
        for (auto& system : _systems) {
            system->update(*this, deltaTime);
        }
        
        _isIterating = false;
        
        flushDestructions();
    }

    void clear() {
        _systems.clear();
        _componentManager.clear();
        _activeEntities.clear();
        _entitiesToDestroy.clear();
        _nextEntityId = 1;
        _isIterating = false;
    }

    bool isIterating() const {
        return _isIterating;
    }
};

} 