#pragma once
#include <SFML/Graphics.hpp>

class ScrollingBackground {
public:
    ScrollingBackground();
    ~ScrollingBackground() = default;
    
    bool initialize(const std::string& texturePath, float windowWidth, float windowHeight);
    
    void update(float deltaTime);
    
    void draw(sf::RenderWindow& window);
    
    void setScrollSpeed(float speed) { _scrollSpeed = speed; }
    float getScrollSpeed() const { return _scrollSpeed; }

private:
    sf::Texture _texture;
    sf::Sprite _sprite1;
    sf::Sprite _sprite2;
    
    float _scrollSpeed;
    float _mapOffset;
    float _mapWidth;
    float _windowWidth;
    float _windowHeight;
}; 