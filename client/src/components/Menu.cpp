#include "components/Menu.hpp"
#include <iostream>
#include "Config.hpp"
Menu::Menu(sf::RenderWindow& window, const std::string& id, MenuType type) 
    : _window(window), _id(id), _type(type) {
    if (!_backgroundTexture.loadFromFile(Config::BACKGROUND_PATH)) {
        std::cerr << "Failed to load background texture" << std::endl;
    }
    _background.setTexture(_backgroundTexture);
    
    sf::Vector2u windowSize = window.getSize();
    sf::Vector2u textureSize = _backgroundTexture.getSize();
    _background.setScale(
        float(windowSize.x) / float(textureSize.x),
        float(windowSize.y) / float(textureSize.y)
    );
}

void Menu::addButton(const std::string& text, const sf::Vector2f& position, 
                    const std::function<void()>& callback) {
    auto button = std::make_unique<Button>(text, position, sf::Vector2f(200.f, 50.f));
    button->setCallback(callback);
    _buttons.push_back(std::move(button));
}

void Menu::handleEvent(const sf::Event& event) {
    for (auto& button : _buttons) {
        button->handleEvent(event, _window);
    }
}

void Menu::draw(sf::RenderWindow& window) {
    window.draw(_background);
    for (auto& button : _buttons) {
        button->draw(window);
    }
}