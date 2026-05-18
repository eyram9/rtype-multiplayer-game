#pragma once
#include <SFML/Graphics.hpp>
#include <cmath>

namespace ecs {
    
    struct Velocity {
        
        float vx {0.0f};
        float vy {0.0f};
        
        float maxSpeed {0.0f};
        
        sf::Vector2f getVector() const {
            return sf::Vector2f(vx, vy);
        }
        
        void setVector(const sf::Vector2f& velocity) {
            vx = velocity.x;
            vy = velocity.y;
        }
        
        float getSpeed() const {
            return std::sqrt(vx * vx + vy * vy);
        }
        
        void clampToMaxSpeed() {
            if (maxSpeed <= 0.0f) return;
            
            float currentSpeed = getSpeed();
            if (currentSpeed > maxSpeed) {
                float ratio = maxSpeed / currentSpeed;
                vx *= ratio;
                vy *= ratio;
            }
        }
        
        void setFromAngleAndSpeed(float angle, float speed) {
            float radians = angle * M_PI / 180.0f;
            vx = std::cos(radians) * speed;
            vy = std::sin(radians) * speed;
        }
        
        void stop() {
            vx = 0.0f;
            vy = 0.0f;
        }
    };
}