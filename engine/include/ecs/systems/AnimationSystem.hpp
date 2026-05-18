#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/Sprite.hpp"
#include "../components/Transform.hpp"
#include "../components/Player.hpp"
#include "../components/Enemy.hpp"
#include "../components/Bullet.hpp"
#include <SFML/Graphics.hpp>

namespace ecs {

class AnimationSystem : public System<AnimationSystem> {
public:
    
    AnimationSystem() = default;
    
    ~AnimationSystem() = default;
    
    void update(Registry& registry, float deltaTime) override;
    
    void initialize(Registry& registry) override;
    
    int getPriority() const override { return 20; }

private:
    
    void updatePlayerAnimations(Registry& registry, float deltaTime);
    
    void updateEnemyAnimations(Registry& registry, float deltaTime);
    
    void updateBulletEffects(Registry& registry, float deltaTime);
    
    void updateExplosionAnimations(Registry& registry, float deltaTime);
    
    void updateSpriteAnimation(Sprite& sprite, float deltaTime);
    
    void synchronizePosition(Sprite& sprite, const Transform& transform);
    
    static constexpr float PLAYER_FRAME_RATE = 12.0f;  
    static constexpr float ENEMY_FRAME_RATE = 8.0f;    
    static constexpr float EXPLOSION_FRAME_RATE = 15.0f; 
    static constexpr float BULLET_SHINE_RATE = 10.0f;   
};

} 