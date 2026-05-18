#include "ecs/systems/EnemyMovementSystem.hpp"
#include "ecs/components/Transform.hpp"
#include "ecs/components/Velocity.hpp"
#include "ecs/components/Enemy.hpp"
#include <cmath>

namespace ecs {

void EnemyMovementSystem::update(Registry& registry, float deltaTime) {
    registry.forEach<Transform, Velocity, Enemy>([&](EntityId id, auto components) {
        auto [transform, velocity, enemy] = components;
        if (transform && velocity && enemy) {
            updateEnemyMovement(*transform, *velocity, *enemy, deltaTime);
        }
    });
}

void EnemyMovementSystem::updateEnemyMovement(Transform& transform, Velocity& velocity, Enemy& enemy, float deltaTime) {
    
    enemy.updateMovementTimer(deltaTime);

    float baseVx = velocity.vx;
    float baseVy = velocity.vy;

    switch (enemy.type) {
        case EnemyType::BASIC:
            
            break;
            
        case EnemyType::ZIGZAG:
            applyZigzagPattern(transform, velocity, enemy, baseVx, baseVy);
            break;
            
        case EnemyType::WAVE:
            applyWavePattern(transform, velocity, enemy, baseVx, baseVy);
            break;
            
        case EnemyType::BIG_ENEMY:
            
            velocity.vx = baseVx * 0.7f;
            velocity.vy = baseVy * 0.7f;
            break;
    }

    transform.x += velocity.vx * deltaTime;
    transform.y += velocity.vy * deltaTime;
}

void EnemyMovementSystem::applyZigzagPattern(Transform& transform, Velocity& velocity, Enemy& enemy, float baseVx, float baseVy) {
    
    float zigzagOffset = std::sin(enemy.movementTimer * 5.0f) * 2.0f;
    
    switch (enemy.spawnSide) {
        case SpawnSide::RIGHT:
            
            velocity.vx = baseVx;
            velocity.vy = zigzagOffset * 50.0f; 
            break;
            
        case SpawnSide::TOP:
        case SpawnSide::BOTTOM:
            
            velocity.vx = zigzagOffset * 50.0f;
            velocity.vy = baseVy;
            break;
    }
}

void EnemyMovementSystem::applyWavePattern(Transform& transform, Velocity& velocity, Enemy& enemy, float baseVx, float baseVy) {
    
    float waveOffset = std::sin(enemy.movementTimer * 3.0f) * 4.0f;
    
    switch (enemy.spawnSide) {
        case SpawnSide::RIGHT:
            
            velocity.vx = baseVx;
            velocity.vy = waveOffset * 30.0f; 
            break;
            
        case SpawnSide::TOP:
        case SpawnSide::BOTTOM:
            
            velocity.vx = waveOffset * 30.0f;
            velocity.vy = baseVy;
            break;
    }
}

void EnemyMovementSystem::applySpecialEnemyMovement(Transform& transform, Velocity& velocity, Enemy& enemy, float baseVx, float baseVy) {
    
    float specialOffset = std::sin(enemy.movementTimer * 2.0f) * 1.5f;
    
    switch (enemy.spawnSide) {
        case SpawnSide::RIGHT:
            velocity.vx = baseVx * 0.8f; 
            velocity.vy = specialOffset * 20.0f;
            break;
            
        case SpawnSide::TOP:
        case SpawnSide::BOTTOM:
            velocity.vx = specialOffset * 20.0f;
            velocity.vy = baseVy * 0.8f;
            break;
    }
}

void EnemyMovementSystem::initialize(Registry& registry) {
    
}

} 