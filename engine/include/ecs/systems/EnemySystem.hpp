#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/Enemy.hpp"
#include "../components/Transform.hpp"
#include "../components/Velocity.hpp"
#include "../components/Health.hpp"
#include "../components/Sprite.hpp"
#include <SFML/Graphics.hpp>
#include <cmath>

namespace ecs {

class EnemySystem : public System<EnemySystem> {
public:
    EnemySystem();
    ~EnemySystem() = default;

    void initialize(Registry& registry) override;

    void update(Registry& registry, float deltaTime) override;

    void setWindowBounds(float width, float height) {
        _windowWidth = width;
        _windowHeight = height;
    }

    int getPriority() const override { return 15; } 

private:
    
    void updateEnemyMovement(Registry& registry, float deltaTime);

    void handleEnemyRespawn(Registry& registry, float deltaTime);

    void cleanupOffscreenEnemies(Registry& registry);

    void applyBasicMovement(const Enemy& enemy, Transform& transform, Velocity& velocity, float deltaTime);

    void applyZigzagMovement(const Enemy& enemy, Transform& transform, Velocity& velocity, float deltaTime);

    void applyWaveMovement(const Enemy& enemy, Transform& transform, Velocity& velocity, float deltaTime);

    void applyBigEnemyMovement(const Enemy& enemy, Transform& transform, Velocity& velocity, float deltaTime);

    bool isOffScreen(const Enemy& enemy, const Transform& transform) const;

    EntityId createRespawnedEnemy(Registry& registry, const Enemy& enemy);

private:
    
    float _windowWidth;
    float _windowHeight;
    
    bool _initialized;
    
    static constexpr float ZIGZAG_FREQUENCY = 5.0f;    
    static constexpr float WAVE_FREQUENCY = 3.0f;      
    static constexpr float ZIGZAG_AMPLITUDE = 2.0f;    
    static constexpr float WAVE_AMPLITUDE = 4.0f;      
    static constexpr float OFFSCREEN_MARGIN = 50.0f;   
};

} 