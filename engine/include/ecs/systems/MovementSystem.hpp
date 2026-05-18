#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/Transform.hpp"
#include "../components/Velocity.hpp"
#include "../components/Player.hpp"
#include <SFML/Graphics.hpp>

namespace ecs {

class MovementSystem : public System<MovementSystem> {
public:
    
    MovementSystem() = default;
    
    ~MovementSystem() = default;
    
    void update(Registry& registry, float deltaTime) override;
    
    void initialize(Registry& registry) override;
    
    int getPriority() const override { return 10; }

private:
    
    void applyMovement(Transform& transform, const Velocity& velocity, float deltaTime);
    
    void applyPlayerMovement(Transform& transform, const Velocity& velocity, 
                           const Player& player, float deltaTime);
    
    void clampToWindowBounds(Transform& transform, float windowWidth, float windowHeight);
};

} 