#pragma once

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <vector>
#include <cmath>

namespace ecs {

enum class SpecialEnemyType {
    SHOOTER,    
    ARMORED,    
    BOSS        
};

struct SpecialEnemy {
    
    SpecialEnemyType specialType {SpecialEnemyType::SHOOTER};
    
    float shootTimer {0.0f};
    float shootCooldown {2.0f};
    bool canShoot {true};
    
    bool requiresSpecialBullets {false};    
    int requiredDamage {1};                 
    
    float specialAnimationTimer {0.0f};
    int specialCurrentFrame {0};
    float specialFrameDuration {0.15f};
    
    struct EnemyBullet {
        sf::Vector2f position {0.0f, 0.0f};
        sf::Vector2f velocity {-200.0f, 0.0f};  
        float lifetime {5.0f};
        float maxLifetime {5.0f};
        
        float animationTimer {0.0f};
        int currentFrame {0};
        float frameDuration {0.1f};
        
        int damage {1};
        bool active {true};
        
        EnemyBullet() = default;
        
        EnemyBullet(const sf::Vector2f& pos, const sf::Vector2f& vel, float life = 5.0f)
            : position(pos), velocity(vel), lifetime(life), maxLifetime(life) {}
    };
    
    std::vector<EnemyBullet> enemyBullets;
    
    explicit SpecialEnemy(SpecialEnemyType type = SpecialEnemyType::SHOOTER)
        : specialType(type) {
        setupShootingParameters();
    }
    
    void setupShootingParameters() {
        switch (specialType) {
            case SpecialEnemyType::SHOOTER:
                shootCooldown = 1.5f;
                requiresSpecialBullets = false;
                requiredDamage = 3;
                break;
            case SpecialEnemyType::ARMORED:
                shootCooldown = 3.0f;
                requiresSpecialBullets = true;
                requiredDamage = 8;
                break;
            case SpecialEnemyType::BOSS:
                shootCooldown = 1.0f;
                requiresSpecialBullets = true;
                requiredDamage = 3;
                break;
        }
    }
    
    void updateShootTimer(float deltaTime) {
        shootTimer += deltaTime;
        if (shootTimer >= shootCooldown) {
            canShoot = true;
            shootTimer = 0.0f;
        }
    }
    
    void updateAnimationTimer(float deltaTime) {
        specialAnimationTimer += deltaTime;
        if (specialAnimationTimer >= specialFrameDuration) {
            specialAnimationTimer = 0.0f;
            specialCurrentFrame++;
            
        }
    }
    
    EnemyBullet createBullet(const sf::Vector2f& position, 
                            const sf::Vector2f& velocity = sf::Vector2f(-200.0f, 0.0f),
                            float lifetime = 5.0f) {
        return EnemyBullet(position, velocity, lifetime);
    }
    
    void addBullet(const EnemyBullet& bullet) {
        enemyBullets.push_back(bullet);
    }
    
    void shoot(const sf::Vector2f& shootPosition, 
               const sf::Vector2f& targetPosition = sf::Vector2f(0.0f, 0.0f)) {
        if (!canShoot) return;
        
        sf::Vector2f bulletVelocity(-200.0f, 0.0f); 
        
        if (specialType == SpecialEnemyType::SHOOTER && 
            targetPosition.x != 0.0f && targetPosition.y != 0.0f) {
            sf::Vector2f direction = targetPosition - shootPosition;
            float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
            if (length > 0) {
                direction /= length;
                bulletVelocity = direction * 200.0f; 
            }
        }
        
        EnemyBullet bullet = createBullet(shootPosition, bulletVelocity);
        addBullet(bullet);
        
        canShoot = false;
        shootTimer = 0.0f;
    }
    
    void updateBullets(float deltaTime, float windowWidth = 1024.0f) {
        for (auto it = enemyBullets.begin(); it != enemyBullets.end();) {
            
            it->position += it->velocity * deltaTime;
            
            it->animationTimer += deltaTime;
            if (it->animationTimer >= it->frameDuration) {
                it->animationTimer = 0.0f;
                it->currentFrame++;
                
            }
            
            it->lifetime -= deltaTime;
            
            if (it->position.x < -50 || it->position.x > windowWidth + 50 || 
                it->position.y < -50 || it->position.y > 800 || 
                it->lifetime <= 0 || !it->active) {
                it = enemyBullets.erase(it);
            } else {
                ++it;
            }
        }
    }
    
    std::vector<sf::FloatRect> getBulletBounds() const {
        std::vector<sf::FloatRect> bounds;
        for (const auto& bullet : enemyBullets) {
            if (bullet.active) {
                
                sf::FloatRect bulletBounds(bullet.position.x - 8, bullet.position.y - 4, 16, 8);
                bounds.push_back(bulletBounds);
            }
        }
        return bounds;
    }
    
    bool canBeDamagedBy(bool isSpecialBullet) const {
        if (requiresSpecialBullets && !isSpecialBullet) {
            return false; 
        }
        return true;
    }
    
    int getDamageAmount() const {
        return requiredDamage;
    }
    
    bool shouldShootAtPlayer(const sf::Vector2f& enemyPosition, 
                           const sf::Vector2f& playerPosition,
                           float maxShootDistance = 400.0f) const {
        if (!canShoot) return false;
        
        float dx = playerPosition.x - enemyPosition.x;
        float dy = playerPosition.y - enemyPosition.y;
        float distance = std::sqrt(dx * dx + dy * dy);
        
        return distance <= maxShootDistance;
    }
    
    void resetShootCooldown() {
        canShoot = true;
        shootTimer = 0.0f;
    }
    
    void clearBullets() {
        enemyBullets.clear();
    }
    
    size_t getActiveBulletCount() const {
        size_t count = 0;
        for (const auto& bullet : enemyBullets) {
            if (bullet.active) count++;
        }
        return count;
    }
};

} 