#pragma once
#include "Button.hpp"
#include <vector>
#include <memory>
#include <string>

enum class MenuType {
    MAIN,
    PAUSE,
    SETTINGS,
    GAME_OVER
};

class Menu {
public:
    Menu(sf::RenderWindow& window, const std::string& id, MenuType type);
    
    void addButton(const std::string& text, const sf::Vector2f& position, 
                  const std::function<void()>& callback);
    void handleEvent(const sf::Event& event);
    void draw(sf::RenderWindow& window);
    
    const std::string& getId() const { return _id; }
    MenuType getType() const { return _type; }
    
private:
    sf::RenderWindow& _window;
    std::vector<std::unique_ptr<Button>> _buttons;
    sf::Sprite _background;
    sf::Texture _backgroundTexture;
    std::string _id;
    MenuType _type;
};