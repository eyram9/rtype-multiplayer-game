#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

class Button {
public:
    Button(); 
    Button(const std::string& text, const sf::Vector2f& position, const sf::Vector2f& size);
    
    void setPosition(float x, float y);
    void setSize(float width, float height);
    void setText(const std::string& text);
    void setColors(const sf::Color& normal, const sf::Color& hover, const sf::Color& textColor);
    void setCallback(const std::function<void()>& callback) { _callback = callback; }
    void setHoverColor(const sf::Color& color);
    void setNormalColor(const sf::Color& color);
    void setHighlighted(bool highlighted);
    
    bool isClicked(const sf::Vector2f& mousePos) const;
    bool contains(const sf::Vector2f& point) const;
    void update(float deltaTime);
    
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window);

private:
    void updateTextPosition();
    void loadFont();

private:
    sf::RectangleShape _shape;
    sf::Text _text;
    sf::Font _font;
    std::function<void()> _callback;
    bool _isHovered;
    bool _isHighlighted;
    sf::Color _normalColor;
    sf::Color _hoverColor;
    sf::Color _textColor;
};