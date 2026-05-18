#include "ecs/systems/CollisionSystem.hpp"
#include "ecs/components/Transform.hpp"
#include "ecs/components/Velocity.hpp"
#include "ecs/components/Health.hpp"
#include "ecs/components/Player.hpp"
#include "ecs/components/Enemy.hpp"
#include "ecs/components/Bullet.hpp"
#include "ecs/components/Sprite.hpp"
#include "ecs/components/Explosion.hpp"
#include <iostream>

namespace ecs {

CollisionSystem::CollisionSystem() {}

void CollisionSystem::update(Registry& registry, float deltaTime) {
    
    checkPlayerBulletCollisions(registry);
    checkEnemyBulletCollisions(registry);
    checkPlayerEnemyCollisions(registry);
}

void CollisionSystem::checkPlayerBulletCollisions(Registry& registry) {
    
    std::vector<EntityId> playerBullets;
    registry.forEach<Transform, Bullet>([&](EntityId id, auto components) {
        auto [transform, bullet] = components;
        if (bullet && bullet->isPlayerBullet) {
            playerBullets.push_back(id);
        }
    });

    std::vector<EntityId> enemies;
    registry.forEach<Transform, Enemy, Health>([&](EntityId id, auto components) {
        auto [transform, enemy, health] = components;
        if (health && health->alive) {
            enemies.push_back(id);
        }
    });

    for (auto bulletId : playerBullets) {
        if (!registry.isEntityValid(bulletId)) continue;
        
        auto* bulletTransform = registry.getComponent<Transform>(bulletId);
        auto* bullet = registry.getComponent<Bullet>(bulletId);
        
        if (!bulletTransform || !bullet) continue;
        
        for (auto enemyId : enemies) {
            if (!registry.isEntityValid(enemyId)) continue;
            
            auto* enemyTransform = registry.getComponent<Transform>(enemyId);
            auto* enemyHealth = registry.getComponent<Health>(enemyId);
            
            if (!enemyTransform || !enemyHealth || !enemyHealth->alive) continue;

            if (checkAABB(*bulletTransform, *enemyTransform)) {
                
                bool damaged = enemyHealth->takeDamage(bullet->damage);
                
                if (damaged) {
                    
                    createExplosion(registry, enemyTransform->x, enemyTransform->y);

                    registry.markForDestruction(bulletId);
                    
                    std::cout << "Enemy hit! Health: " << enemyHealth->current << "/" << enemyHealth->maximum << std::endl;
                    
                    if (!enemyHealth->alive) {
                        std::cout << "Enemy destroyed!" << std::endl;
                    }
                }
                break; 
            }
        }
    }
}

void CollisionSystem::checkEnemyBulletCollisions(Registry& registry) {
    
    std::vector<EntityId> enemyBullets;
    registry.forEach<Transform, Bullet>([&](EntityId id, auto components) {
        auto [transform, bullet] = components;
        if (bullet && !bullet->isPlayerBullet) {
            enemyBullets.push_back(id);
        }
    });

    EntityId playerId = 0;
    registry.forEach<Transform, Player, Health>([&](EntityId id, auto components) {
        auto [transform, player, health] = components;
        if (health && health->alive) {
            playerId = id;
        }
    });
    
    if (playerId == 0) return; 
    
    auto* playerTransform = registry.getComponent<Transform>(playerId);
    auto* playerHealth = registry.getComponent<Health>(playerId);
    
    if (!playerTransform || !playerHealth || !playerHealth->alive) return;

    for (auto bulletId : enemyBullets) {
        if (!registry.isEntityValid(bulletId)) continue;
        
        auto* bulletTransform = registry.getComponent<Transform>(bulletId);
        auto* bullet = registry.getComponent<Bullet>(bulletId);
        
        if (!bulletTransform || !bullet) continue;

        if (checkAABB(*bulletTransform, *playerTransform)) {
            
            bool damaged = playerHealth->takeDamage(bullet->damage);
            
            if (damaged) {
                
                createExplosion(registry, bulletTransform->x, bulletTransform->y);

                registry.markForDestruction(bulletId);
                
                std::cout << "Player hit! Health: " << playerHealth->current << "/" << playerHealth->maximum << std::endl;
                
                if (!playerHealth->alive) {
                    std::cout << "Player destroyed!" << std::endl;
                }
            }
        }
    }
}

void CollisionSystem::checkPlayerEnemyCollisions(Registry& registry) {
    
    EntityId playerId = 0;
    registry.forEach<Transform, Player, Health>([&](EntityId id, auto components) {
        auto [transform, player, health] = components;
        if (health && health->alive) {
            playerId = id;
        }
    });
    
    if (playerId == 0) return; 
    
    auto* playerTransform = registry.getComponent<Transform>(playerId);
    auto* playerHealth = registry.getComponent<Health>(playerId);
    
    if (!playerTransform || !playerHealth || !playerHealth->alive) return;

    registry.forEach<Transform, Enemy, Health>([&](EntityId id, auto components) {
        auto [transform, enemy, health] = components;
        if (health && health->alive) {
            
            if (checkAABB(*transform, *playerTransform)) {
                
                bool damaged = playerHealth->takeDamage(25); 
                
                if (damaged) {
                    
                    float collisionX = (transform->x + playerTransform->x) / 2.0f;
                    float collisionY = (transform->y + playerTransform->y) / 2.0f;
                    createExplosion(registry, collisionX, collisionY);
                    
                    std::cout << "Player collision with enemy! Health: " << playerHealth->current << "/" << playerHealth->maximum << std::endl;
                    
                    if (!playerHealth->alive) {
                        std::cout << "Player destroyed by collision!" << std::endl;
                    }
                }
            }
        }
    });
}

void CollisionSystem::createExplosion(Registry& registry, float x, float y) {
    auto explosionId = registry.createEntity();

    Transform transform{x, y, 0.0f, 1.0f, 1.0f, 64.0f, 64.0f};
    registry.addComponent<Transform>(explosionId, transform);

    Explosion explosion(0.08f, 6); 
    registry.addComponent<Explosion>(explosionId, explosion);

    Sprite sprite;
    if (sprite.loadFromFiles("assets/textures/explosion/expo", ".gif", 6)) {
        sprite.setAnimationParams(0.08f, false); 
        registry.addComponent<Sprite>(explosionId, sprite);
    }
}

bool CollisionSystem::checkAABB(const Transform& a, const Transform& b) {
    return (a.x < b.x + b.width &&
            a.x + a.width > b.x &&
            a.y < b.y + b.height &&
            a.y + a.height > b.y);
}

sf::FloatRect CollisionSystem::getCollisionBounds(const Transform& transform) {
    return sf::FloatRect(transform.x, transform.y, transform.width, transform.height);
}

void CollisionSystem::initialize(Registry& registry) {
    std::cout << "CollisionSystem initialized" << std::endl;
}

} 