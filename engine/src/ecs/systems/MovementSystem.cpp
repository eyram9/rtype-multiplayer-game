#include "ecs/systems/MovementSystem.hpp"
#include "ecs/components/Transform.hpp"
#include "ecs/components/Velocity.hpp"
#include "ecs/components/Player.hpp"
#include "ecs/components/Enemy.hpp"
#include "ecs/components/Bullet.hpp"
#include <iostream>

namespace ecs {

void MovementSystem::update(Registry& registry, float deltaTime) {
    
    registry.forEach<Transform, Velocity>([&](EntityId id, auto components) {
        auto [transform, velocity] = components;
        if (!transform || !velocity) return;

        auto* player = registry.getComponent<Player>(id);
        auto* enemy = registry.getComponent<Enemy>(id);
        
        if (player) {
            applyPlayerMovement(*transform, *velocity, *player, deltaTime);
        } else if (!enemy) {
            
            applyMovement(*transform, *velocity, deltaTime);
        }

        auto* bullet = registry.getComponent<Bullet>(id);
        if (bullet && (transform->x > 1100.0f || transform->x < -100.0f || 
                      transform->y > 900.0f || transform->y < -100.0f)) {
            registry.markForDestruction(id);
        }
        
        if (enemy && transform->x < -100.0f) {
            registry.markForDestruction(id);
        }
    });
}

void MovementSystem::initialize(Registry& registry) {
    std::cout << "MovementSystem initialized" << std::endl;
}

void MovementSystem::applyMovement(Transform& transform, const Velocity& velocity, float deltaTime) {
    transform.x += velocity.vx * deltaTime;
    transform.y += velocity.vy * deltaTime;
}

void MovementSystem::applyPlayerMovement(Transform& transform, const Velocity& velocity, 
                                       const Player& player, float deltaTime) {
    
    transform.x += velocity.vx * deltaTime;
    transform.y += velocity.vy * deltaTime;

    clampToWindowBounds(transform, player.windowWidth, player.windowHeight);
}

void MovementSystem::clampToWindowBounds(Transform& transform, float windowWidth, float windowHeight) {
    float halfWidth = transform.width / 2.0f;
    float halfHeight = transform.height / 2.0f;
    
    if (transform.x < halfWidth) transform.x = halfWidth;
    if (transform.x > windowWidth - halfWidth) transform.x = windowWidth - halfWidth;
    if (transform.y < halfHeight) transform.y = halfHeight;
    if (transform.y > windowHeight - halfHeight) transform.y = windowHeight - halfHeight;
}

} 