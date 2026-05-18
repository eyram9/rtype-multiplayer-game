#pragma once
#include <SFML/Graphics.hpp>

namespace ecs {
    
    struct Transform {
        
        float x {0.0f};
        float y {0.0f};
        
        float rotation {0.0f};
        
        float scaleX {1.0f};
        float scaleY {1.0f};
        
        float width {0.0f};
        float height {0.0f};
        
        sf::Vector2f getCenter() const {
            return sf::Vector2f(x + width / 2.0f, y + height / 2.0f);
        }
        
        sf::FloatRect getBounds() const {
            return sf::FloatRect(x, y, width, height);
        }
        
        void setCenterPosition(float centerX, float centerY) {
            x = centerX - width / 2.0f;
            y = centerY - height / 2.0f;
        }
        
        void updateBounds(float spriteWidth, float spriteHeight) {
            width = spriteWidth * scaleX;
            height = spriteHeight * scaleY;
        }
    };
}