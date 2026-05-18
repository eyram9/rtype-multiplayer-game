#pragma once

#include "../core/Registry.hpp"
#include "../components/Transform.hpp"
#include "../components/Velocity.hpp"
#include "../components/Enemy.hpp"

namespace ecs {

class EnemyMovementSystem {
public:
    EnemyMovementSystem() = default;
    ~EnemyMovementSystem() = default;
    
    void initialize(Registry& registry);
    void update(Registry& registry, float deltaTime);

private:
    void updateEnemyMovement(Transform& transform, Velocity& velocity, Enemy& enemy, float deltaTime);
    void applyZigzagPattern(Transform& transform, Velocity& velocity, Enemy& enemy, float baseVx, float baseVy);
    void applyWavePattern(Transform& transform, Velocity& velocity, Enemy& enemy, float baseVx, float baseVy);
    void applySpecialEnemyMovement(Transform& transform, Velocity& velocity, Enemy& enemy, float baseVx, float baseVy);
};

}