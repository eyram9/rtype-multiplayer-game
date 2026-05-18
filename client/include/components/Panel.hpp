#pragma once
#include <SFML/Graphics.hpp>

class Panel : public sf::Drawable {
public:
    Panel(float x, float y, float width, float height);
    
    void setPosition(float x, float y);
    void setSize(float width, float height);
    void setColor(const sf::Color& color);
    sf::FloatRect getBounds() const;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

private:
    sf::RectangleShape _rectangle;
};