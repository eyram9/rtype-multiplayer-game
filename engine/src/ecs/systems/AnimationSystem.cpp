#include "ecs/systems/AnimationSystem.hpp"
#include "ecs/components/Transform.hpp"
#include "ecs/components/Sprite.hpp"
#include "ecs/components/Explosion.hpp"
#include "ecs/components/Bullet.hpp"
#include <iostream>
#include <cmath>

namespace ecs {

void AnimationSystem::update(Registry& registry, float deltaTime) {
    updatePlayerAnimations(registry, deltaTime);
    updateEnemyAnimations(registry, deltaTime);
    updateBulletEffects(registry, deltaTime);
    updateExplosionAnimations(registry, deltaTime);
}

void AnimationSystem::initialize(Registry& registry) {
    std::cout << "AnimationSystem initialized" << std::endl;
}

void AnimationSystem::updatePlayerAnimations(Registry& registry, float deltaTime) {
    registry.forEach<Transform, Sprite, Player>([&](EntityId id, auto components) {
        auto [transform, sprite, player] = components;
        if (transform && sprite && player) {
            updateSpriteAnimation(*sprite, deltaTime);
            synchronizePosition(*sprite, *transform);
        }
    });
}

void AnimationSystem::updateEnemyAnimations(Registry& registry, float deltaTime) {
    registry.forEach<Transform, Sprite, Enemy>([&](EntityId id, auto components) {
        auto [transform, sprite, enemy] = components;
        if (transform && sprite && enemy) {
            updateSpriteAnimation(*sprite, deltaTime);
            synchronizePosition(*sprite, *transform);
        }
    });
}

void AnimationSystem::updateBulletEffects(Registry& registry, float deltaTime) {
    registry.forEach<Transform, Sprite, Bullet>([&](EntityId id, auto components) {
        auto [transform, sprite, bullet] = components;
        if (transform && sprite && bullet) {
            updateSpriteAnimation(*sprite, deltaTime);
            synchronizePosition(*sprite, *transform);

            if (bullet->isPlayerBullet && bullet->type == BulletType::SPECIAL) {
                
                static float pulseTimer = 0.0f;
                pulseTimer += deltaTime * 5.0f;
                float scale = 1.0f + 0.3f * std::sin(pulseTimer);
                sprite->setScale(scale, scale);
            }
        }
    });
}

void AnimationSystem::updateExplosionAnimations(Registry& registry, float deltaTime) {
    std::vector<EntityId> explosionsToRemove;
    
    registry.forEach<Transform, Sprite, Explosion>([&](EntityId id, auto components) {
        auto [transform, sprite, explosion] = components;
        if (transform && sprite && explosion) {
            explosion->update(deltaTime);
            updateSpriteAnimation(*sprite, deltaTime);
            synchronizePosition(*sprite, *transform);

            if (explosion->shouldBeDestroyed()) {
                explosionsToRemove.push_back(id);
            }
        }
    });

    for (auto id : explosionsToRemove) {
        registry.markForDestruction(id);
    }
}

void AnimationSystem::updateSpriteAnimation(Sprite& sprite, float deltaTime) {
    sprite.updateAnimation(deltaTime);
}

void AnimationSystem::synchronizePosition(Sprite& sprite, const Transform& transform) {
    sprite.setPosition(transform.x, transform.y);
}

} 