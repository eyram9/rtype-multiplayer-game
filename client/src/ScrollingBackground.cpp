#include "ScrollingBackground.hpp"
#include <iostream>
#include <algorithm> 

ScrollingBackground::ScrollingBackground() 
    : _scrollSpeed(100.0f), _mapOffset(0.0f), _mapWidth(0.0f), 
      _windowWidth(1024.0f), _windowHeight(768.0f) {
}

bool ScrollingBackground::initialize(const std::string& texturePath, float windowWidth, float windowHeight) {
    _windowWidth = windowWidth;
    _windowHeight = windowHeight;
    
    if (!_texture.loadFromFile(texturePath)) {
        std::cerr << "Failed to load background texture: " << texturePath << std::endl;
        return false;
    }
    
    _texture.setSmooth(false);
    
    float textureWidth = static_cast<float>(_texture.getSize().x);
    float textureHeight = static_cast<float>(_texture.getSize().y);

    float scaleX = _windowWidth / textureWidth;
    float scaleY = _windowHeight / textureHeight;

    float scaleFactor = std::max(scaleX, scaleY); 
    
    _sprite1.setTexture(_texture);
    _sprite2.setTexture(_texture);
    _sprite1.setScale(scaleFactor, scaleFactor);
    _sprite2.setScale(scaleFactor, scaleFactor);
    
    _mapWidth = textureWidth * scaleFactor;
    
    _mapOffset = 0.0f;

    _sprite1.setPosition(_mapOffset, 0);
    _sprite2.setPosition(_mapOffset + _mapWidth, 0);
    
    std::cout << "Loaded scrolling background: " << texturePath << std::endl;
    
    return true;
}

void ScrollingBackground::update(float deltaTime) {
    
    _mapOffset -= _scrollSpeed * deltaTime;
    
    if (_mapOffset <= -_mapWidth) {
        _mapOffset += _mapWidth;
    }
    
    _sprite1.setPosition(_mapOffset, 0);
    _sprite2.setPosition(_mapOffset + _mapWidth, 0);
}

void ScrollingBackground::draw(sf::RenderWindow& window) {
    
    window.draw(_sprite1);
    window.draw(_sprite2);
} 