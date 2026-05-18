#include "components/Button.hpp"
#include <iostream>

Button::Button() 
    : _isHovered(false), _isHighlighted(false),
      _normalColor(sf::Color(70, 130, 180)),
      _hoverColor(sf::Color(100, 149, 237)),
      _textColor(sf::Color::White) {
    loadFont();
    _shape.setFillColor(_normalColor);
}

Button::Button(const std::string& text, const sf::Vector2f& position, const sf::Vector2f& size)
    : _isHovered(false), _isHighlighted(false),
      _normalColor(sf::Color(70, 130, 180)),
      _hoverColor(sf::Color(100, 149, 237)),
      _textColor(sf::Color::White) {
    
    loadFont();
    
    _shape.setPosition(position);
    _shape.setSize(size);
    _shape.setFillColor(_normalColor);
    
    _text.setString(text);
    _text.setFont(_font);
    _text.setCharacterSize(24);
    _text.setFillColor(_textColor);
    
    updateTextPosition();
}

void Button::loadFont() {
    if (!_font.loadFromFile("assets/fonts/Breaking Road.ttf")) {
        std::cerr << "Warning: Could not load Breaking Road font, using default font" << std::endl;
        
    } else {
        std::cout << "Breaking Road font loaded successfully for buttons" << std::endl;
    }
}

void Button::setPosition(float x, float y) {
    _shape.setPosition(x, y);
    updateTextPosition();
}

void Button::setSize(float width, float height) {
    _shape.setSize(sf::Vector2f(width, height));
    updateTextPosition();
}

void Button::setText(const std::string& text) {
    _text.setString(text);
    _text.setFont(_font);
    _text.setCharacterSize(24);
    _text.setFillColor(_textColor);
    updateTextPosition();
}

void Button::setColors(const sf::Color& normal, const sf::Color& hover, const sf::Color& textColor) {
    _normalColor = normal;
    _hoverColor = hover;
    _textColor = textColor;
    _text.setFillColor(_textColor);
    _shape.setFillColor(_isHighlighted || _isHovered ? _hoverColor : _normalColor);
}

void Button::setHoverColor(const sf::Color& color) {
    _hoverColor = color;
}

void Button::setNormalColor(const sf::Color& color) {
    _normalColor = color;
    if (!_isHovered && !_isHighlighted) {
        _shape.setFillColor(_normalColor);
    }
}

void Button::setHighlighted(bool highlighted) {
    _isHighlighted = highlighted;
    _shape.setFillColor(_isHighlighted || _isHovered ? _hoverColor : _normalColor);
}

bool Button::isClicked(const sf::Vector2f& mousePos) const {
    return _shape.getGlobalBounds().contains(mousePos);
}

bool Button::contains(const sf::Vector2f& point) const {
    return _shape.getGlobalBounds().contains(point);
}

void Button::update(float deltaTime) {
    
}

void Button::updateTextPosition() {
    sf::FloatRect textBounds = _text.getLocalBounds();
    sf::Vector2f shapePos = _shape.getPosition();
    sf::Vector2f shapeSize = _shape.getSize();
    
    _text.setPosition(
        shapePos.x + (shapeSize.x - textBounds.width) / 2.0f - textBounds.left,
        shapePos.y + (shapeSize.y - textBounds.height) / 2.0f - textBounds.top
    );
}

void Button::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    sf::Vector2f worldPos = window.mapPixelToCoords(mousePos);
    
    bool wasHovered = _isHovered;
    _isHovered = _shape.getGlobalBounds().contains(worldPos);
    
    if (_isHovered != wasHovered) {
        _shape.setFillColor(_isHovered || _isHighlighted ? _hoverColor : _normalColor);
    }
    
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left && _isHovered) {
            if (_callback) {
                _callback();
            }
        }
    }
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(_shape);
    window.draw(_text);
}