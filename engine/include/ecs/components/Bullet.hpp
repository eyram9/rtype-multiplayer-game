#pragma once

namespace ecs {

enum class BulletType {
    NORMAL,         
    SPECIAL,        
    ENEMY_BULLET    
};

struct Bullet {
    
    float speed {400.0f};
    float lifetime {3.0f};
    float maxLifetime {3.0f};
    
    BulletType type {BulletType::NORMAL};
    int damage {1};
    bool isSpecial {false};
    
    int ownerId {-1};           
    bool isPlayerBullet {true}; 
    
    bool hasShineEffect {false};
    float shineTimer {0.0f};
    float shineFrameDuration {0.1f};
    int shineFrame {0};
    int maxShineFrames {2};     
    
    bool hasChargeEffect {false};
    float chargeEffectTimer {0.0f};
    float chargeEffectDuration {0.2f};
    
    bool hasTrailEffect {false};
    float trailTimer {0.0f};
    float trailSpawnRate {0.05f};
    
    Bullet(BulletType bulletType = BulletType::NORMAL, float bulletSpeed = 400.0f, 
           float bulletLifetime = 3.0f, int bulletDamage = 1)
        : type(bulletType), speed(bulletSpeed), lifetime(bulletLifetime), 
          maxLifetime(bulletLifetime), damage(bulletDamage) {
        
        switch (bulletType) {
            case BulletType::NORMAL:
                isSpecial = false;
                hasShineEffect = true;  
                break;
                
            case BulletType::SPECIAL:
                isSpecial = true;
                hasShineEffect = false;
                hasChargeEffect = true;
                hasTrailEffect = true;
                damage = 3;             
                break;
                
            case BulletType::ENEMY_BULLET:
                isSpecial = false;
                hasShineEffect = false;
                isPlayerBullet = false;
                damage = 1;
                break;
        }
    }
    
    bool updateLifetime(float deltaTime) {
        lifetime -= deltaTime;
        return lifetime > 0.0f;
    }
    
    void updateShineEffect(float deltaTime) {
        if (!hasShineEffect) return;
        
        shineTimer += deltaTime;
        if (shineTimer >= shineFrameDuration) {
            shineFrame = (shineFrame + 1) % maxShineFrames;
            shineTimer = 0.0f;
        }
    }
    
    void updateChargeEffect(float deltaTime) {
        if (!hasChargeEffect) return;
        
        chargeEffectTimer += deltaTime;
        if (chargeEffectTimer >= chargeEffectDuration) {
            chargeEffectTimer = 0.0f;
        }
    }
    
    bool updateTrailEffect(float deltaTime) {
        if (!hasTrailEffect) return false;
        
        trailTimer += deltaTime;
        if (trailTimer >= trailSpawnRate) {
            trailTimer = 0.0f;
            return true;
        }
        return false;
    }
    
    bool isExpired() const {
        return lifetime <= 0.0f;
    }
    
    float getLifetimePercentage() const {
        return lifetime / maxLifetime;
    }
    
    void setOwner(int id, bool playerOwned = true) {
        ownerId = id;
        isPlayerBullet = playerOwned;
    }
    
    bool canCollideWith(int entityId, bool isPlayerEntity) const {
        
        if (entityId == ownerId) return false;
        
        if (isPlayerBullet && isPlayerEntity) return false;
        
        if (!isPlayerBullet && !isPlayerEntity) return false;
        
        return true;
    }
};

} 