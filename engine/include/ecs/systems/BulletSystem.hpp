#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/Player.hpp"
#include "../components/Transform.hpp"
#include "../components/Velocity.hpp"
#include "../components/Sprite.hpp"
#include "../components/Bullet.hpp"
#include "../components/ShootingCooldown.hpp"
#include <SFML/Graphics.hpp>
#include <memory>

class AudioManager;

namespace ecs {

class BulletSystem : public System<BulletSystem> {
public:
    BulletSystem();
    ~BulletSystem() = default;

    void initialize(Registry& registry) override;

    void update(Registry& registry, float deltaTime) override;

    void setAudioManager(AudioManager* audioManager);

    void setWindowWidth(float width) { _windowWidth = width; }

    int getPriority() const override { return 20; } 

private:
    
    void handleShooting(Registry& registry, float deltaTime);

    void updateBulletMovement(Registry& registry, float deltaTime);

    void updateShineEffects(Registry& registry, float deltaTime);

    void handleSpecialBulletCharging(Registry& registry, float deltaTime);

    void cleanupOffscreenBullets(Registry& registry);

    EntityId createNormalBullet(Registry& registry, const sf::Vector2f& position, int ownerId);

    EntityId createSpecialBullet(Registry& registry, const sf::Vector2f& position, int ownerId, float chargePercentage);

    bool loadBulletTextures();

    void setupBulletSprite(Sprite& sprite, const Bullet& bullet);

private:
    
    AudioManager* _audioManager;
    
    float _windowWidth;
    
    sf::Texture _normalBulletTexture;
    sf::Texture _specialBulletTexture;
    sf::Texture _shineTexture0;
    sf::Texture _shineTexture1;
    sf::Texture _chargeTexture;
    
    bool _initialized;
    
    static constexpr float NORMAL_BULLET_SPEED = 400.0f;
    static constexpr float SPECIAL_BULLET_SPEED = 500.0f;
    static constexpr float BULLET_LIFETIME = 3.0f;
    static constexpr float SHINE_FRAME_TIME = 0.08f; 
    static constexpr float CHARGE_TIME = 1.0f;       
    static constexpr float MIN_CHARGE_TIME = 0.3f;   
};

} 