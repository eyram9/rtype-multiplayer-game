#pragma once
#include <unordered_map>
#include <string>
#include <memory>

template<typename T>
class ResourceManager {
public:
    std::shared_ptr<T> load(const std::string& path) {
        auto it = _resources.find(path);
        if (it != _resources.end()) {
            return it->second;
        }
        
        auto resource = std::make_shared<T>();
        if (!resource->loadFromFile(path)) {
            return nullptr;
        }
        
        _resources[path] = resource;
        return resource;
    }
    
    void unload(const std::string& path) {
        _resources.erase(path);
    }
    
    void clear() {
        _resources.clear();
    }
    
private:
    std::unordered_map<std::string, std::shared_ptr<T>> _resources;
};