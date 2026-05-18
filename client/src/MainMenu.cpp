#include "MainMenu.hpp"
#include <iostream>

MainMenu::MainMenu(sf::RenderWindow& window) 
    : _window(window), _selectedAction(AppState::MAIN_MENU), _selectedButtonIndex(0) {
    
    setupBackground();
    setupButtons();
}

void MainMenu::setupBackground() {
    
    if (_backgroundTexture.loadFromFile("assets/textures/menu_background.png")) {
        _backgroundSprite.setTexture(_backgroundTexture);
        
        sf::Vector2u textureSize = _backgroundTexture.getSize();
        sf::Vector2u windowSize = _window.getSize();
        
        float scaleX = static_cast<float>(windowSize.x) / textureSize.x;
        float scaleY = static_cast<float>(windowSize.y) / textureSize.y;
        _backgroundSprite.setScale(scaleX, scaleY);
    }
    
    if (!_font.loadFromFile("assets/fonts/Breaking Road.ttf")) {
        std::cerr << "Warning: Could not load Breaking Road font for title, using default font" << std::endl;
    } else {
        std::cout << "Breaking Road font loaded successfully for main menu title" << std::endl;
    }
    
    _titleText.setString("R-TYPE");
    _titleText.setFont(_font); 
    _titleText.setCharacterSize(72);
    _titleText.setFillColor(sf::Color::White);
    _titleText.setStyle(sf::Text::Bold);
    
    sf::FloatRect titleBounds = _titleText.getLocalBounds();
    _titleText.setPosition(
        (1024 - titleBounds.width) / 2.0f,
        100.0f
    );
}

void MainMenu::setupButtons() {
    float windowWidth = 1024.0f;
    float windowHeight = 768.0f;
    float buttonWidth = 200.0f;
    float buttonHeight = 60.0f;
    float buttonX = (windowWidth - buttonWidth) / 2.0f;
    float startY = 280.0f;
    float buttonSpacing = 70.0f;
    
    _playButton = std::make_shared<Button>();
    _playButton->setPosition(buttonX, startY);
    _playButton->setSize(buttonWidth, buttonHeight);
    _playButton->setText("PLAY");
    _playButton->setColors(sf::Color(70, 130, 180), sf::Color(100, 149, 237), sf::Color::White);
    _buttons.push_back(_playButton);
    
    _tutorialButton = std::make_shared<Button>();
    _tutorialButton->setPosition(buttonX, startY + buttonSpacing);
    _tutorialButton->setSize(buttonWidth, buttonHeight);
    _tutorialButton->setText("TUTORIEL");
    _tutorialButton->setColors(sf::Color(255, 165, 0), sf::Color(255, 200, 0), sf::Color::White);
    _buttons.push_back(_tutorialButton);
    
    _settingsButton = std::make_shared<Button>();
    _settingsButton->setPosition(buttonX, startY + 2 * buttonSpacing);
    _settingsButton->setSize(buttonWidth, buttonHeight);
    _settingsButton->setText("SETTINGS");
    _settingsButton->setColors(sf::Color(70, 130, 180), sf::Color(100, 149, 237), sf::Color::White);
    _buttons.push_back(_settingsButton);
    
    _exitButton = std::make_shared<Button>();
    _exitButton->setPosition(buttonX, startY + 3 * buttonSpacing);
    _exitButton->setSize(buttonWidth, buttonHeight);
    _exitButton->setText("EXIT");
    _exitButton->setColors(sf::Color(70, 130, 180), sf::Color(100, 149, 237), sf::Color::White);
    _buttons.push_back(_exitButton);
    
    _buttons[_selectedButtonIndex]->setHighlighted(true);
}

void MainMenu::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code) {
            case sf::Keyboard::Up:
                _buttons[_selectedButtonIndex]->setHighlighted(false);
                _selectedButtonIndex = (_selectedButtonIndex - 1 + _buttons.size()) % _buttons.size();
                _buttons[_selectedButtonIndex]->setHighlighted(true);
                break;
                
            case sf::Keyboard::Down:
                _buttons[_selectedButtonIndex]->setHighlighted(false);
                _selectedButtonIndex = (_selectedButtonIndex + 1) % _buttons.size();
                _buttons[_selectedButtonIndex]->setHighlighted(true);
                break;
                
            case sf::Keyboard::Enter:
            case sf::Keyboard::Space:
                if (_selectedButtonIndex == 0) {
                    onPlayClicked();
                } else if (_selectedButtonIndex == 1) {
                    onTutorialClicked();
                } else if (_selectedButtonIndex == 2) {
                    onSettingsClicked();
                } else if (_selectedButtonIndex == 3) {
                    onExitClicked();
                }
                break;
                
            case sf::Keyboard::Escape:
                onExitClicked();
                break;
                
            default:
                break;
        }
    }
    
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(event.mouseButton.x, event.mouseButton.y);
            
            for (size_t i = 0; i < _buttons.size(); ++i) {
                if (_buttons[i]->isClicked(mousePos)) {
                    _buttons[_selectedButtonIndex]->setHighlighted(false);
                    _selectedButtonIndex = i;
                    _buttons[_selectedButtonIndex]->setHighlighted(true);
                    
                    if (i == 0) onPlayClicked();
                    else if (i == 1) onTutorialClicked();
                    else if (i == 2) onSettingsClicked();
                    else if (i == 3) onExitClicked();
                    break;
                }
            }
        }
    }
    
    if (event.type == sf::Event::MouseMoved) {
        sf::Vector2f mousePos(event.mouseMove.x, event.mouseMove.y);
        
        for (size_t i = 0; i < _buttons.size(); ++i) {
            if (_buttons[i]->contains(mousePos)) {
                if (_selectedButtonIndex != static_cast<int>(i)) {
                    _buttons[_selectedButtonIndex]->setHighlighted(false);
                    _selectedButtonIndex = i;
                    _buttons[_selectedButtonIndex]->setHighlighted(true);
                }
                break;
            }
        }
    }
}

void MainMenu::update(float deltaTime) {
    for (auto& button : _buttons) {
        button->update(deltaTime);
    }
}

void MainMenu::draw() {
    
    if (_backgroundTexture.getSize().x > 0) {
        _window.draw(_backgroundSprite);
    } else {
        
        _window.clear(sf::Color(20, 30, 50));
    }
    
    _window.draw(_titleText);
    
    for (auto& button : _buttons) {
        button->draw(_window);
    }
}

void MainMenu::onPlayClicked() {
    std::cout << "PLAY button clicked - Going to room menu!" << std::endl;
    _selectedAction = AppState::ROOM_MENU;
}

void MainMenu::onTutorialClicked() {
    std::cout << "TUTORIEL button clicked - Opening tutorial!" << std::endl;
    _selectedAction = AppState::TUTORIAL;
}

void MainMenu::onSettingsClicked() {
    std::cout << "SETTINGS button clicked - Opening settings!" << std::endl;
    _selectedAction = AppState::SETTINGS_MENU;
}

void MainMenu::onExitClicked() {
    std::cout << "EXIT button clicked - Exiting game!" << std::endl;
    _window.close();
} 