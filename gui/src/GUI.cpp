#include "GUI.hpp"
#include <iostream>

GUI::GUI(sf::RenderWindow& window) : _window(window) {
}

void GUI::render() {
    if (_activeMenu) {
        _activeMenu->draw(_window);
    }
}

void GUI::handleInput(const sf::Event& event) {
    if (_activeMenu) {
        _activeMenu->handleEvent(event);
    }
}

void GUI::addMenu(std::shared_ptr<Menu> menu) {
    _menus.push_back(menu);
}

void GUI::setActiveMenu(const std::string& menuId) {
    for (auto& menu : _menus) {
        if (menu->getId() == menuId) {
            _activeMenu = menu;
            break;
        }
    }
} 