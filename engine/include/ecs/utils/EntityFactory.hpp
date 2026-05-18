#pragma once

#include "../core/Registry.hpp"
#include "../components/Transform.hpp"
#include "../components/Velocity.hpp"
#include "../components/Sprite.hpp"
#include "../components/Health.hpp"
#include "../components/Player.hpp"
#include "../components/Enemy.hpp"
#include "../components/SpecialEnemy.hpp"
#include "../components/Bullet.hpp"
#include "../components/Audio.hpp"
#include "../components/ShootingCooldown.hpp"
#include "../components/Explosion.hpp"
#include "SpriteLoader.hpp"

class AudioManager;

namespace ecs {

class EntityFactory {
public:
    
    static EntityId createPlayer(Registry& registry, int playerId, float x, float y, 
                                float speed, float windowWidth, float windowHeight, 
                                AudioManager* audioManager = nullptr) {
        EntityId entity = registry.createEntity();
        
        Transform transform;
        transform.x = x;
        transform.y = y;
        
        Velocity velocity;
        velocity.maxSpeed = speed;
        
        Sprite sprite;
        if (!SpriteLoader::loadPlayerSprites(sprite)) {
            
            std::cerr << "[EntityFactory] Warning: Failed to load player sprites for entity " << entity << std::endl;
        } else {
            
            sf::Vector2f dimensions = sprite.getDimensions();
            transform.updateBounds(dimensions.x, dimensions.y);
            sprite.setPosition(x, y);
        }
        
        Health health;
        health.current = 100;
        health.maximum = 100;
        health.alive = true;
        health.invulnerabilityDuration = 1.0f; 
        
        Player player(playerId, speed);
        player.setWindowBounds(windowWidth, windowHeight);
        
        ShootingCooldown shootingCooldown;
        shootingCooldown.normalMaxCooldown = 0.2f;   
        shootingCooldown.specialMaxCooldown = 1.0f;  
        shootingCooldown.chargeTime = 1.0f;          
        
        Audio audio;
        audio.setAudioManager(audioManager);
        audio.isGameplaySound = true;
        
        registry.addComponent(entity, std::move(transform));
        registry.addComponent(entity, std::move(velocity));
        registry.addComponent(entity, std::move(sprite));
        registry.addComponent(entity, std::move(health));
        registry.addComponent(entity, std::move(player));
        registry.addComponent(entity, std::move(shootingCooldown));
        registry.addComponent(entity, std::move(audio));
        
        return entity;
    }
    
    static EntityId createEnemy(Registry& registry, int enemyId, float x, float y, 
                               EnemyType type, SpawnSide spawnSide, float speed) {
        EntityId entity = registry.createEntity();
        
        Transform transform;
        transform.x = x;
        transform.y = y;
        
        Velocity velocity;
        velocity.maxSpeed = speed;
        
        Sprite sprite;
        if (!SpriteLoader::loadEnemySprites(sprite, type)) {
            std::cerr << "[EntityFactory] Warning: Failed to load enemy sprites for entity " << entity << std::endl;
        } else {
            
            sf::Vector2f dimensions = sprite.getDimensions();
            transform.updateBounds(dimensions.x, dimensions.y);
            sprite.setPosition(x, y);
        }
        
        Health health;
        switch (type) {
            case EnemyType::BASIC:
            case EnemyType::ZIGZAG:
            case EnemyType::WAVE:
                health.current = 1;
                health.maximum = 1;
                break;
            case EnemyType::BIG_ENEMY:
                health.current = 3;
                health.maximum = 3;
                break;
        }
        health.alive = true;
        health.invulnerabilityDuration = 0.0f; 
        
        Enemy enemy(enemyId, type, spawnSide, speed);
        enemy.setInitialPosition(sf::Vector2f(x, y));
        
        switch (type) {
            case EnemyType::ZIGZAG:
                enemy.setZigzagPattern(50.0f); 
                break;
            case EnemyType::WAVE:
                enemy.setWavePattern(30.0f, 2.0f); 
                break;
            default:
                break;
        }
        
        registry.addComponent(entity, std::move(transform));
        registry.addComponent(entity, std::move(velocity));
        registry.addComponent(entity, std::move(sprite));
        registry.addComponent(entity, std::move(health));
        registry.addComponent(entity, std::move(enemy));
        
        return entity;
    }
    
    static EntityId createBullet(Registry& registry, float x, float y, float vx, float vy, 
                                BulletType type, int ownerId = -1, bool isPlayerBullet = true,
                                AudioManager* audioManager = nullptr) {
        EntityId entity = registry.createEntity();
        
        Transform transform;
        transform.x = x;
        transform.y = y;
        
        Velocity velocity;
        velocity.vx = vx;
        velocity.vy = vy;
        velocity.maxSpeed = 0.0f; 
        
        Sprite sprite;
        if (!SpriteLoader::loadBulletSprites(sprite, type)) {
            std::cerr << "[EntityFactory] Warning: Failed to load bullet sprites for entity " << entity << std::endl;
        } else {
            
            sf::Vector2f dimensions = sprite.getDimensions();
            transform.updateBounds(dimensions.x, dimensions.y);
            sprite.setPosition(x, y);
        }
        
        Bullet bullet(type, std::sqrt(vx * vx + vy * vy), 3.0f); 
        bullet.setOwner(ownerId, isPlayerBullet);
        
        Audio audio;
        audio.setAudioManager(audioManager);
        audio.configureBulletSound(type == BulletType::SPECIAL);
        audio.playOnCreate = true; 
        
        registry.addComponent(entity, std::move(transform));
        registry.addComponent(entity, std::move(velocity));
        registry.addComponent(entity, std::move(sprite));
        registry.addComponent(entity, std::move(bullet));
        registry.addComponent(entity, std::move(audio));
        
        return entity;
    }
    
    static EntityId createExplosion(Registry& registry, float x, float y, 
                                   AudioManager* audioManager = nullptr) {
        EntityId entity = registry.createEntity();
        
        Transform transform;
        transform.x = x;
        transform.y = y;
        
        Sprite sprite;
        if (!SpriteLoader::loadExplosionSprites(sprite)) {
            std::cerr << "[EntityFactory] Warning: Failed to load explosion sprites for entity " << entity << std::endl;
        } else {
            
            sprite.setAnimationParams(0.1f, false); 
            sprite.resetAnimation();
            
            sf::Vector2f dimensions = sprite.getDimensions();
            transform.updateBounds(dimensions.x, dimensions.y);
            sprite.setPosition(x, y);
        }
        
        Explosion explosion;
        explosion.setTiming(0.1f, 6); 
        
        Audio audio;
        audio.setAudioManager(audioManager);
        audio.configureExplosionSound();
        audio.playOnCreate = true; 
        
        registry.addComponent(entity, std::move(transform));
        registry.addComponent(entity, std::move(sprite));
        registry.addComponent(entity, std::move(explosion));
        registry.addComponent(entity, std::move(audio));
        
        return entity;
    }
    
    static EntityId createSpecialEnemy(Registry& registry, int enemyId, float x, float y, 
                                      SpecialEnemyType specialType, float speed,
                                      AudioManager* audioManager = nullptr) {
        EntityId entity = registry.createEntity();
        
        Transform transform;
        transform.x = x;
        transform.y = y;
        
        Velocity velocity;
        velocity.maxSpeed = speed;
        
        Sprite sprite;
        std::string typeStr;
        switch (specialType) {
            case SpecialEnemyType::SHOOTER: typeStr = "shooter"; break;
            case SpecialEnemyType::ARMORED: typeStr = "armored"; break;
            case SpecialEnemyType::BOSS: typeStr = "boss"; break;
        }
        
        if (!SpriteLoader::loadSpecialEnemySprites(sprite, typeStr)) {
            std::cerr << "[EntityFactory] Warning: Failed to load special enemy sprites for entity " << entity << std::endl;
        } else {
            
            sf::Vector2f dimensions = sprite.getDimensions();
            transform.updateBounds(dimensions.x, dimensions.y);
            sprite.setPosition(x, y);
        }
        
        Health health;
        switch (specialType) {
            case SpecialEnemyType::SHOOTER:
                health.current = 3;
                health.maximum = 3;
                break;
            case SpecialEnemyType::ARMORED:
                health.current = 8;
                health.maximum = 8;
                break;
            case SpecialEnemyType::BOSS:
                health.current = 150;
                health.maximum = 150;
                break;
        }
        health.alive = true;
        health.invulnerabilityDuration = 0.0f;
        
        EnemyType movementType;
        switch (specialType) {
            case SpecialEnemyType::SHOOTER: movementType = EnemyType::ZIGZAG; break;
            case SpecialEnemyType::ARMORED: movementType = EnemyType::WAVE; break;
            case SpecialEnemyType::BOSS: movementType = EnemyType::WAVE; break;
        }
        
        Enemy enemy(enemyId, movementType, SpawnSide::RIGHT, speed);
        enemy.setInitialPosition(sf::Vector2f(x, y));
        
        if (movementType == EnemyType::ZIGZAG) {
            enemy.setZigzagPattern(50.0f);
        } else if (movementType == EnemyType::WAVE) {
            enemy.setWavePattern(30.0f, 2.0f);
        }
        
        SpecialEnemy specialEnemy(specialType);
        
        Audio audio;
        audio.setAudioManager(audioManager);
        audio.isGameplaySound = true;
        
        registry.addComponent(entity, std::move(transform));
        registry.addComponent(entity, std::move(velocity));
        registry.addComponent(entity, std::move(sprite));
        registry.addComponent(entity, std::move(health));
        registry.addComponent(entity, std::move(enemy));
        registry.addComponent(entity, std::move(specialEnemy));
        registry.addComponent(entity, std::move(audio));
        
        return entity;
    }
    
    static EntityId createShineEffect(Registry& registry, float x, float y, float lifetime = 0.5f) {
        EntityId entity = registry.createEntity();
        
        Transform transform;
        transform.x = x;
        transform.y = y;
        
        Sprite sprite;
        if (!SpriteLoader::loadShineSprites(sprite)) {
            std::cerr << "[EntityFactory] Warning: Failed to load shine effect sprites for entity " << entity << std::endl;
        } else {
            
            sf::Vector2f dimensions = sprite.getDimensions();
            transform.updateBounds(dimensions.x, dimensions.y);
            sprite.setPosition(x, y);
        }
        
        registry.addComponent(entity, std::move(transform));
        registry.addComponent(entity, std::move(sprite));
        
        return entity;
    }
    
    static EntityId createBackground(Registry& registry, float x, float y, 
                                   const std::string& backgroundType = "back1") {
        EntityId entity = registry.createEntity();
        
        Transform transform;
        transform.x = x;
        transform.y = y;
        
        Velocity velocity;
        velocity.vx = -50.0f; 
        velocity.vy = 0.0f;
        velocity.maxSpeed = 0.0f; 
        
        Sprite sprite;
        if (!SpriteLoader::loadBackgroundSprite(sprite, backgroundType)) {
            std::cerr << "[EntityFactory] Warning: Failed to load background sprite for entity " << entity << std::endl;
        } else {
            
            sf::Vector2f dimensions = sprite.getDimensions();
            transform.updateBounds(dimensions.x, dimensions.y);
            sprite.setPosition(x, y);
        }
        
        registry.addComponent(entity, std::move(transform));
        registry.addComponent(entity, std::move(velocity));
        registry.addComponent(entity, std::move(sprite));
        
        return entity;
    }

private:
    
    EntityFactory() = delete;
};

} 