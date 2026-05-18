#include "../../client/include/components/Panel.hpp"

Panel::Panel(float x, float y, float width, float height) {
    _rectangle.setPosition(x, y);
    _rectangle.setSize(sf::Vector2f(width, height));
    _rectangle.setFillColor(sf::Color(50, 50, 50, 180));
    _rectangle.setOutlineColor(sf::Color::White);
    _rectangle.setOutlineThickness(2.0f);
}

void Panel::setPosition(float x, float y) {
    _rectangle.setPosition(x, y);
}

void Panel::setSize(float width, float height) {
    _rectangle.setSize(sf::Vector2f(width, height));
}

void Panel::setColor(const sf::Color& color) {
    _rectangle.setFillColor(color);
}

void Panel::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(_rectangle, states);
}

sf::FloatRect Panel::getBounds() const {
    return _rectangle.getGlobalBounds();
} 