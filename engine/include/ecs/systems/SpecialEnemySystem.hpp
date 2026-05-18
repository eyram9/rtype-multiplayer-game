#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/SpecialEnemy.hpp"
#include "../components/Enemy.hpp"
#include "../components/Transform.hpp"
#include "../components/Velocity.hpp"
#include "../components/Health.hpp"
#include "../components/Sprite.hpp"
#include "../components/Player.hpp"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

namespace ecs {

class SpecialEnemySystem : public System<SpecialEnemySystem> {
public:
    SpecialEnemySystem();
    ~SpecialEnemySystem() = default;

    void initialize(Registry& registry) override;

    void update(Registry& registry, float deltaTime) override;

    void setRenderWindow(sf::RenderWindow* window) {
        _renderWindow = window;
    }

    void setWindowBounds(float width, float height) {
        _windowWidth = width;
        _windowHeight = height;
    }

    int getPriority() const override { return 16; } 

    bool shouldStopBackground(Registry& registry) const;

    std::vector<sf::FloatRect> getAllEnemyBulletBounds(Registry& registry) const;

    bool handlePlayerBulletCollision(Registry& registry, EntityId enemyEntity, 
                                   const sf::FloatRect& bulletBounds, bool isSpecialBullet);

private:
    
    void updateShooting(Registry& registry, float deltaTime);

    void updateEnemyBullets(Registry& registry, float deltaTime);

    void renderEnemyBullets(Registry& registry);

    void updateSpecialAnimations(Registry& registry, float deltaTime);

    void handleBossMechanics(Registry& registry, float deltaTime);

    sf::Vector2f findClosestPlayer(Registry& registry, const sf::Vector2f& enemyPosition) const;

    bool loadEnemyBulletTextures();

    std::vector<sf::Texture> loadSpecialEnemyTextures(SpecialEnemyType specialType);

    sf::Sprite createEnemyBulletSprite(const SpecialEnemy::EnemyBullet& bullet) const;

    bool shouldShootAtPlayer(const SpecialEnemy& specialEnemy, 
                           const sf::Vector2f& enemyPos, 
                           const sf::Vector2f& playerPos) const;

    bool applyDamageToSpecialEnemy(Registry& registry, EntityId enemyEntity,
                                 SpecialEnemy& specialEnemy, Health& health, 
                                 bool isSpecialBullet);

private:
    
    sf::RenderWindow* _renderWindow;
    
    float _windowWidth;
    float _windowHeight;
    
    bool _initialized;
    
    std::vector<sf::Texture> _enemyBulletTextures;
    
    std::vector<sf::Texture> _shooterTextures;
    std::vector<sf::Texture> _armoredTextures;
    std::vector<sf::Texture> _bossTextures;
    
    bool _bossActive;
    float _bossBackgroundTimer;
    
    static constexpr float SHOOT_RANGE = 400.0f;           
    static constexpr float BOSS_BACKGROUND_DELAY = 0.5f;   
    static constexpr float BULLET_CLEANUP_MARGIN = 50.0f;  
    static constexpr float ARMORED_RESISTANCE_FACTOR = 0.5f; 
    
    struct ShootingParams {
        float cooldown;
        float range;
        float bulletSpeed;
        bool requiresSpecialBullets;
        int damage;
    };
    
    static const ShootingParams SHOOTER_PARAMS;
    static const ShootingParams ARMORED_PARAMS;
    static const ShootingParams BOSS_PARAMS;
};

} 