#pragma once

namespace ecs {
    
    struct Health {
        
        int current {100};
        int maximum {100};
        
        bool alive {true};
        bool invulnerable {false};
        
        float invulnerabilityTimer {0.0f};
        float invulnerabilityDuration {1.0f};  
        
        bool takeDamage(int damage) {
            if (invulnerable || !alive || damage <= 0) {
                return false;
            }
            
            current -= damage;
            if (current <= 0) {
                current = 0;
                alive = false;
            }
            
            activateInvulnerability();
            return true;
        }
        
        bool heal(int healAmount) {
            if (!alive || healAmount <= 0 || current >= maximum) {
                return false;
            }
            
            current += healAmount;
            if (current > maximum) {
                current = maximum;
            }
            
            return true;
        }
        
        void setMaxHealth(int maxHealth, bool restoreToFull = false) {
            maximum = maxHealth;
            if (restoreToFull || current > maximum) {
                current = maximum;
            }
        }
        
        void restoreToFull() {
            current = maximum;
            alive = true;
        }
        
        void kill() {
            current = 0;
            alive = false;
        }
        
        void activateInvulnerability() {
            invulnerable = true;
            invulnerabilityTimer = invulnerabilityDuration;
        }
        
        void activateInvulnerability(float duration) {
            invulnerable = true;
            invulnerabilityTimer = duration;
        }
        
        void updateInvulnerability(float deltaTime) {
            if (invulnerable) {
                invulnerabilityTimer -= deltaTime;
                if (invulnerabilityTimer <= 0.0f) {
                    invulnerable = false;
                    invulnerabilityTimer = 0.0f;
                }
            }
        }
        
        float getHealthPercentage() const {
            if (maximum <= 0) return 0.0f;
            return static_cast<float>(current) / static_cast<float>(maximum);
        }
        
        bool isFullHealth() const {
            return current >= maximum;
        }
        
        bool isCriticalHealth(float threshold = 0.25f) const {
            return getHealthPercentage() <= threshold;
        }
    };
}