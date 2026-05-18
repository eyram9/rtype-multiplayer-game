#include "ecs/systems/BossSystem.hpp"
#include "ecs/components/Player.hpp"
#include "ecs/components/Sprite.hpp"
#include "ecs/utils/EntityFactory.hpp"
#include <cmath>
#include <iostream>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace ecs {

BossSystem::BossSystem() {
}

void BossSystem::initialize(Registry& registry) {
    
}

void BossSystem::update(Registry& registry, float deltaTime) {
    
    registry.forEach<Boss, Transform, Health, Velocity>([&](EntityId entityId, auto components) {
        auto [boss, transform, health, velocity] = components;
        
        if (!boss || !transform || !health || !velocity) {
            return;
        }

        boss->updateHealthPercent(static_cast<float>(health->current), static_cast<float>(health->maximum));

        updateBoss(registry, entityId, *boss, *transform, *health, *velocity, deltaTime);
    });
}

void BossSystem::updateBoss(Registry& registry, EntityId bossId, Boss& boss,
                            Transform& transform, Health& health, Velocity& velocity,
                            float deltaTime) {
    boss.attackTimer += deltaTime;
    boss.movementTimer += deltaTime;

    float movementIntensity = 1.0f - boss.currentHealthPercent; 
    float oscillationSpeed = 1.5f + movementIntensity * 2.0f; 

    float verticalOffset = std::sin(boss.movementTimer * oscillationSpeed) * (30.0f + movementIntensity * 50.0f);

    float horizontalOffset = std::cos(boss.movementTimer * oscillationSpeed * 0.7f) * (20.0f + movementIntensity * 40.0f);

    if (boss.currentAttack != AttackPattern::RAM_ATTACK || !boss.isRamming) {
        transform.x = boss.basePosition.x + horizontalOffset;
        transform.y = boss.basePosition.y + verticalOffset;
    }

    if (boss.currentAttack == AttackPattern::NONE || boss.isAttackComplete()) {
        
        if (boss.attackCooldown > 0.0f) {
            boss.attackCooldown -= deltaTime;
            return;
        }

        AttackPattern nextAttack = boss.getNextAttackPattern();
        boss.startAttack(nextAttack);
        
        std::cout << "Boss Phase " << static_cast<int>(boss.currentPhase) + 1 
                  << " (HP: " << static_cast<int>(boss.currentHealthPercent * 100) << "%)"
                  << " - Attack: " << static_cast<int>(nextAttack) << std::endl;
    }

    sf::Vector2f playerPos = findPlayerPosition(registry);

    updateAttackPattern(registry, bossId, boss, transform, deltaTime);
}

void BossSystem::updateAttackPattern(Registry& registry, EntityId bossId, Boss& boss,
                                    Transform& transform, float deltaTime) {
    sf::Vector2f playerPos = findPlayerPosition(registry);
    
    switch (boss.currentAttack) {
        case AttackPattern::MISSILE_BARRAGE:
            executeMissileBarrage(registry, bossId, boss, transform, deltaTime);
            break;
            
        case AttackPattern::LASER_SWEEP:
            executeLaserSweep(registry, bossId, boss, transform, playerPos, deltaTime);
            break;
            
        case AttackPattern::RAM_ATTACK:
            executeRamAttack(registry, bossId, boss, transform, playerPos, deltaTime);
            break;
            
        default:
            
            break;
    }
}

void BossSystem::executeMissileBarrage(Registry& registry, EntityId bossId, Boss& boss,
                                       Transform& transform, float deltaTime) {
    boss.lastMissileSpawn += deltaTime;

    if (boss.missilesRemaining > 0 && boss.lastMissileSpawn >= boss.missileSpawnInterval) {
        boss.lastMissileSpawn = 0.0f;

        sf::Vector2f playerPos = findPlayerPosition(registry);
        sf::Vector2f direction = playerPos - sf::Vector2f(transform.x, transform.y);

        float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        if (length > 0.0f) {
            direction.x /= length;
            direction.y /= length;
        } else {
            direction = sf::Vector2f(-1.0f, 0.0f); 
        }

        float spreadAngle = (boss.missilesRemaining - 4) * 15.0f; 
        float rad = spreadAngle * M_PI / 180.0f;
        float cosAngle = std::cos(rad);
        float sinAngle = std::sin(rad);
        
        sf::Vector2f bulletDirection;
        bulletDirection.x = direction.x * cosAngle - direction.y * sinAngle;
        bulletDirection.y = direction.x * sinAngle + direction.y * cosAngle;
        
        float bulletSpeed = 250.0f;
        spawnBossBullet(registry, transform, bulletDirection, bulletSpeed, 2);
        
        boss.missilesRemaining--;
        
        if (boss.missilesRemaining == 0) {
            boss.attackCooldown = 1.5f; 
        }
    }
}

void BossSystem::executeLaserSweep(Registry& registry, EntityId bossId, Boss& boss,
                                  Transform& transform, sf::Vector2f playerPos, float deltaTime) {
    
    float angleChange = boss.laserSpeed * deltaTime;
    
    if (boss.laserSweepingLeft) {
        boss.laserAngle -= angleChange;
        if (boss.laserAngle <= 135.0f) { 
            boss.laserAngle = 135.0f;
            boss.laserSweepingLeft = false;
        }
    } else {
        boss.laserAngle += angleChange;
        if (boss.laserAngle >= 225.0f) { 
            boss.laserAngle = 225.0f;
            boss.laserSweepingLeft = true;
        }
    }

    static float laserSpawnTimer = 0.0f;
    laserSpawnTimer += deltaTime;
    
    if (laserSpawnTimer >= 0.15f) { 
        laserSpawnTimer = 0.0f;

        float rad = boss.laserAngle * M_PI / 180.0f;
        sf::Vector2f direction(std::cos(rad), std::sin(rad));
        
        float bulletSpeed = 300.0f;
        spawnBossBullet(registry, transform, direction, bulletSpeed, 2);
    }
}

void BossSystem::executeRamAttack(Registry& registry, EntityId bossId, Boss& boss,
                                  Transform& transform, sf::Vector2f playerPos, float deltaTime) {
    if (!boss.isRamming) {
        
        boss.ramTarget = playerPos;
        boss.isRamming = true;
        std::cout << "Boss RAM ATTACK initiated!" << std::endl;
    }

    sf::Vector2f direction = boss.ramTarget - sf::Vector2f(transform.x, transform.y);
    float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    
    if (distance > 10.0f) {
        
        direction.x /= distance;
        direction.y /= distance;
        
        transform.x += direction.x * boss.ramSpeed * deltaTime;
        transform.y += direction.y * boss.ramSpeed * deltaTime;
    } else {
        
        boss.isRamming = false;
        
        sf::Vector2f returnDir = boss.basePosition - sf::Vector2f(transform.x, transform.y);
        float returnDist = std::sqrt(returnDir.x * returnDir.x + returnDir.y * returnDir.y);
        
        if (returnDist > 10.0f) {
            returnDir.x /= returnDist;
            returnDir.y /= returnDist;
            transform.x += returnDir.x * boss.ramSpeed * 0.5f * deltaTime;
            transform.y += returnDir.y * boss.ramSpeed * 0.5f * deltaTime;
        } else {
            
            transform.x = boss.basePosition.x;
            transform.y = boss.basePosition.y;
            boss.attackCooldown = 2.0f;
        }
    }
}

void BossSystem::spawnBossBullet(Registry& registry, const Transform& bossTransform,
                                const sf::Vector2f& direction, float speed, int damage) {
    float bulletX = bossTransform.x;
    float bulletY = bossTransform.y;
    
    float vx = direction.x * speed;
    float vy = direction.y * speed;

    EntityFactory::createBullet(registry, bulletX, bulletY, vx, vy,
                               BulletType::ENEMY_BULLET, -1, false, nullptr);
}

sf::Vector2f BossSystem::findPlayerPosition(Registry& registry) {
    
    sf::Vector2f playerPos(100.0f, 384.0f); 
    
    registry.forEach<Player, Transform>([&](EntityId entityId, auto components) {
        auto [player, transform] = components;
        if (player && transform) {
            playerPos = sf::Vector2f(transform->x, transform->y);
        }
    });
    
    return playerPos;
}

}

