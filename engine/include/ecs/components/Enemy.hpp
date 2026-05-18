#pragma once

#include <SFML/System/Vector2.hpp>

namespace ecs {

enum class EnemyType {
    BASIC,      
    ZIGZAG,     
    WAVE,       
    SHOOTER,    
    BIG_ENEMY   
};

enum class SpawnSide {
    RIGHT,      
    TOP,        
    BOTTOM      
};

struct Enemy {
    
    int enemyId {0};
    
    EnemyType type {EnemyType::BASIC};
    SpawnSide spawnSide {SpawnSide::RIGHT};
    
    float movementTimer {0.0f};
    float speed {120.0f};
    
    float zigzagAmplitude {50.0f};      
    float waveAmplitude {30.0f};        
    float waveFrequency {2.0f};         
    float patternOffset {0.0f};         
    
    bool shouldRespawn {true};
    sf::Vector2f respawnPosition {0.0f, 0.0f};
    float respawnTimer {0.0f};
    float respawnDelay {2.0f};
    
    sf::Vector2f initialPosition {0.0f, 0.0f};
    float totalMovementTime {0.0f};

    bool canShoot {false};
    float shootTimer {0.0f};
    float shootInterval {2.0f}; 
    float lastShotTime {0.0f};
    
    Enemy(int id = 0, EnemyType enemyType = EnemyType::BASIC, 
          SpawnSide spawn = SpawnSide::RIGHT, float enemySpeed = 120.0f)
        : enemyId(id), type(enemyType), spawnSide(spawn), speed(enemySpeed) {}
    
    void setRespawnConfig(const sf::Vector2f& position, float delay = 2.0f) {
        respawnPosition = position;
        respawnDelay = delay;
        shouldRespawn = true;
    }
    
    void setZigzagPattern(float amplitude) {
        zigzagAmplitude = amplitude;
    }
    
    void setWavePattern(float amplitude, float frequency) {
        waveAmplitude = amplitude;
        waveFrequency = frequency;
    }
    
    void setInitialPosition(const sf::Vector2f& position) {
        initialPosition = position;
        totalMovementTime = 0.0f;
    }
    
    void updateMovementTimer(float deltaTime) {
        movementTimer += deltaTime;
        totalMovementTime += deltaTime;
    }
    
    void resetMovementTimer() {
        movementTimer = 0.0f;
    }
    
    bool canRespawn() const {
        return shouldRespawn && respawnTimer >= respawnDelay;
    }
    
    void updateRespawnTimer(float deltaTime) {
        if (shouldRespawn) {
            respawnTimer += deltaTime;
        }
    }
    
    void resetRespawnTimer() {
        respawnTimer = 0.0f;
    }
    
    void enableShooting(float interval = 2.0f) {
        canShoot = true;
        shootInterval = interval;
        shootTimer = 0.0f;
    }
    
    void updateShootTimer(float deltaTime) {
        if (canShoot) {
            shootTimer += deltaTime;
        }
    }
    
    bool canShootNow() const {
        return canShoot && shootTimer >= shootInterval;
    }
    
    void resetShootTimer() {
        shootTimer = 0.0f;
        lastShotTime = totalMovementTime;
    }
};

} 