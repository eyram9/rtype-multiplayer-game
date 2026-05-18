#pragma once

#include "../core/Registry.hpp"
#include "../components/Transform.hpp"
#include <SFML/Graphics.hpp>

namespace ecs {

class CollisionSystem {
public:
    CollisionSystem();
    ~CollisionSystem() = default;

    void initialize(Registry& registry);
    void update(Registry& registry, float deltaTime);

private:
    
    void checkPlayerBulletCollisions(Registry& registry);
    void checkEnemyBulletCollisions(Registry& registry);
    void checkPlayerEnemyCollisions(Registry& registry);

    void createExplosion(Registry& registry, float x, float y);
    bool checkAABB(const Transform& a, const Transform& b);
    sf::FloatRect getCollisionBounds(const Transform& transform);
};

} 