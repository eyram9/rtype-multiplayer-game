#pragma once
#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include "components/Menu.hpp"

class GUI {
public:
    GUI(sf::RenderWindow& window);
    void render();
    void handleInput(const sf::Event& event);
    void addMenu(std::shared_ptr<Menu> menu);
    void setActiveMenu(const std::string& menuId);

private:
    sf::RenderWindow& _window;
    std::vector<std::shared_ptr<Menu>> _menus;
    std::shared_ptr<Menu> _activeMenu;
};