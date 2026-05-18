#pragma once

namespace ecs {

struct ShootingCooldown {
    
    float normalCooldown {0.0f};
    float specialCooldown {0.0f};
    
    float normalMaxCooldown {0.2f};     
    float specialMaxCooldown {1.0f};    
    
    bool isCharging {false};
    float chargeTimer {0.0f};
    float chargeTime {1.0f};            
    float minChargeTime {0.3f};         
    
    bool canFireSpecial {false};
    bool isFullyCharged {false};
    float chargePercentage {0.0f};
    
    bool autoFireNormal {false};        
    bool autoFireSpecial {false};       
    
    ShootingCooldown(float normalCooldownTime = 0.2f, float specialCooldownTime = 1.0f, 
                    float specialChargeTime = 1.0f)
        : normalMaxCooldown(normalCooldownTime), specialMaxCooldown(specialCooldownTime),
          chargeTime(specialChargeTime) {}
    
    void updateCooldowns(float deltaTime) {
        if (normalCooldown > 0.0f) {
            normalCooldown -= deltaTime;
            if (normalCooldown < 0.0f) {
                normalCooldown = 0.0f;
            }
        }
        
        if (specialCooldown > 0.0f) {
            specialCooldown -= deltaTime;
            if (specialCooldown < 0.0f) {
                specialCooldown = 0.0f;
            }
        }
    }
    
    void updateCharging(float deltaTime, bool isChargingInput) {
        if (isChargingInput && specialCooldown <= 0.0f) {
            
            if (!isCharging) {
                isCharging = true;
                chargeTimer = 0.0f;
            }
            
            chargeTimer += deltaTime;
            chargePercentage = chargeTimer / chargeTime;
            
            canFireSpecial = chargeTimer >= minChargeTime;
            isFullyCharged = chargeTimer >= chargeTime;
            
            if (chargeTimer > chargeTime) {
                chargeTimer = chargeTime;
                chargePercentage = 1.0f;
            }
        } else {
            
            if (isCharging && canFireSpecial) {
                
                isCharging = false;
            } else if (isCharging) {
                
                resetCharging();
            }
        }
    }
    
    bool canFireNormal() const {
        return normalCooldown <= 0.0f;
    }
    
    bool canFireSpecialBullet() const {
        return canFireSpecial && !isCharging && specialCooldown <= 0.0f;
    }
    
    void fireNormal() {
        normalCooldown = normalMaxCooldown;
    }
    
    void fireSpecial() {
        specialCooldown = specialMaxCooldown;
        resetCharging();
    }
    
    void resetCharging() {
        isCharging = false;
        chargeTimer = 0.0f;
        chargePercentage = 0.0f;
        canFireSpecial = false;
        isFullyCharged = false;
    }
    
    float getChargePercentage() const {
        return chargePercentage;
    }
    
    bool isCurrentlyCharging() const {
        return isCharging;
    }
    
    bool isAtFullCharge() const {
        return isFullyCharged;
    }
    
    float getNormalCooldownPercentage() const {
        return normalCooldown / normalMaxCooldown;
    }
    
    float getSpecialCooldownPercentage() const {
        return specialCooldown / specialMaxCooldown;
    }
    
    void setCooldownTimes(float normalTime, float specialTime) {
        normalMaxCooldown = normalTime;
        specialMaxCooldown = specialTime;
    }
    
    void setChargeTimes(float fullChargeTime, float minimumChargeTime) {
        chargeTime = fullChargeTime;
        minChargeTime = minimumChargeTime;
    }
};

} 