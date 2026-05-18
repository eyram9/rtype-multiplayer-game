#pragma once

#include "Types.hpp"

namespace ecs {

class Registry;

class ISystem {
public:
    virtual ~ISystem() = default;
    
    virtual void update(Registry& registry, float deltaTime) = 0;
    
    virtual void initialize(Registry& registry) {}
    
    virtual void cleanup(Registry& registry) {}
    
    virtual int getPriority() const { return 0; }
    
    virtual bool isEnabled() const { return _enabled; }
    
    virtual void setEnabled(bool enabled) { _enabled = enabled; }

protected:
    bool _enabled = true;
};

template<typename Derived>
class System : public ISystem {
public:
    
    static std::size_t getSystemTypeId() {
        static std::size_t id = _nextSystemTypeId++;
        return id;
    }

private:
    static std::size_t _nextSystemTypeId;
};

template<typename Derived>
std::size_t System<Derived>::_nextSystemTypeId = 0;

} 