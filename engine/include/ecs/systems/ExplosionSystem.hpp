#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/Explosion.hpp"
#include "../components/Sprite.hpp"
#include "../components/Transform.hpp"
#include "../components/Audio.hpp"
#include <SFML/Graphics.hpp>
#include <vector>

namespace ecs {

class ExplosionSystem : public System<ExplosionSystem> {
public:
    
    ExplosionSystem() = default;
    
    ~ExplosionSystem() = default;
    
    void initialize(Registry& registry) override;
    
    void update(Registry& registry, float deltaTime) override;
    
    int getPriority() const override { return 35; }

private:
    
    void updateExplosionLifecycle(Registry& registry, float deltaTime);
    
    void updateExplosionAnimations(Registry& registry, float deltaTime);
    
    void handleExplosionAudio(Registry& registry);
    
    void cleanupFinishedExplosions(Registry& registry);
    
    void synchronizeExplosionWithSprite(Explosion& explosion, Sprite& sprite, float deltaTime);
    
    bool shouldDestroyExplosion(const Explosion& explosion, const Sprite& sprite) const;

private:
    
    bool _initialized {false};
    
    std::vector<EntityId> _entitiesToDestroy;
    
    static constexpr float EXPLOSION_FRAME_DURATION = 0.1f;  
    static constexpr int EXPLOSION_FRAME_COUNT = 6;          
    static constexpr float EXPLOSION_TOTAL_DURATION = EXPLOSION_FRAME_DURATION * EXPLOSION_FRAME_COUNT;
};

} 