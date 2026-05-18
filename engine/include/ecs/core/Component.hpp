#pragma once

#include "Types.hpp"
#include <vector>
#include <unordered_map>
#include <memory>
#include <typeinfo>
#include <typeindex>

namespace ecs {

class IComponentStorage {
public:
    virtual ~IComponentStorage() = default;
    
    virtual void removeComponent(EntityId entity) = 0;
    
    virtual bool hasComponent(EntityId entity) const = 0;
    
    virtual void clear() = 0;
};

template<typename T>
class ComponentStorage : public IComponentStorage {
private:
    std::unordered_map<EntityId, T> _components;

public:
    
    void addComponent(EntityId entity, const T& component) {
        _components[entity] = component;
    }
    
    void addComponent(EntityId entity, T&& component) {
        _components[entity] = std::move(component);
    }
    
    T* getComponent(EntityId entity) {
        auto it = _components.find(entity);
        return (it != _components.end()) ? &it->second : nullptr;
    }
    
    const T* getComponent(EntityId entity) const {
        auto it = _components.find(entity);
        return (it != _components.end()) ? &it->second : nullptr;
    }
    
    void removeComponent(EntityId entity) override {
        _components.erase(entity);
    }
    
    bool hasComponent(EntityId entity) const override {
        return _components.find(entity) != _components.end();
    }
    
    void clear() override {
        _components.clear();
    }
    
    const std::unordered_map<EntityId, T>& getAllComponents() const {
        return _components;
    }
    
    std::unordered_map<EntityId, T>& getAllComponents() {
        return _components;
    }
};

class ComponentManager {
private:
    std::unordered_map<std::type_index, std::unique_ptr<IComponentStorage>> _componentStorages;
    ComponentTypeId _nextComponentTypeId = 0;
    std::unordered_map<std::type_index, ComponentTypeId> _componentTypeIds;

public:
    
    template<typename T>
    ComponentTypeId getComponentTypeId() {
        std::type_index typeIndex(typeid(T));
        auto it = _componentTypeIds.find(typeIndex);
        if (it == _componentTypeIds.end()) {
            ComponentTypeId id = _nextComponentTypeId++;
            _componentTypeIds[typeIndex] = id;
            return id;
        }
        return it->second;
    }
    
    template<typename T>
    ComponentStorage<T>& getComponentStorage() {
        std::type_index typeIndex(typeid(T));
        auto it = _componentStorages.find(typeIndex);
        if (it == _componentStorages.end()) {
            auto storage = std::make_unique<ComponentStorage<T>>();
            ComponentStorage<T>* storagePtr = storage.get();
            _componentStorages[typeIndex] = std::move(storage);
            return *storagePtr;
        }
        return static_cast<ComponentStorage<T>&>(*it->second);
    }
    
    template<typename T>
    void addComponent(EntityId entity, const T& component) {
        getComponentStorage<T>().addComponent(entity, component);
    }
    
    template<typename T>
    void addComponent(EntityId entity, T&& component) {
        getComponentStorage<T>().addComponent(entity, std::move(component));
    }
    
    template<typename T>
    T* getComponent(EntityId entity) {
        return getComponentStorage<T>().getComponent(entity);
    }
    
    template<typename T>
    const T* getComponent(EntityId entity) const {
        std::type_index typeIndex(typeid(T));
        auto it = _componentStorages.find(typeIndex);
        if (it != _componentStorages.end()) {
            return static_cast<const ComponentStorage<T>&>(*it->second).getComponent(entity);
        }
        return nullptr;
    }
    
    template<typename T>
    bool hasComponent(EntityId entity) const {
        std::type_index typeIndex(typeid(T));
        auto it = _componentStorages.find(typeIndex);
        if (it != _componentStorages.end()) {
            return it->second->hasComponent(entity);
        }
        return false;
    }
    
    template<typename T>
    void removeComponent(EntityId entity) {
        std::type_index typeIndex(typeid(T));
        auto it = _componentStorages.find(typeIndex);
        if (it != _componentStorages.end()) {
            it->second->removeComponent(entity);
        }
    }
    
    void removeAllComponents(EntityId entity) {
        for (auto& [typeIndex, storage] : _componentStorages) {
            storage->removeComponent(entity);
        }
    }
    
    void clear() {
        for (auto& [typeIndex, storage] : _componentStorages) {
            storage->clear();
        }
    }
};

} 