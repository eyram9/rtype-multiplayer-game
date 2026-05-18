#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <map>
#include "../../engine/include/ecs/components/VersusStats.hpp"

class VersusHUD {
public:
    VersusHUD() {
        if (!_font.loadFromFile("assets/fonts/arial.ttf")) {
            std::cerr << "Failed to load font for Versus HUD" << std::endl;
        }
        
        setupUI();
    }
    
    void update(const ecs::VersusStats& stats) {
        _stats = stats;
        updateTimerDisplay();
    }
    
    void render(sf::RenderWindow& window) {
        window.draw(_timerBackground);
        window.draw(_timerBar);
        window.draw(_timerLabel);
        window.draw(_timerText);
        
        if (_stats.gameEnded) {
            window.draw(_gameOverOverlay);
            window.draw(_gameOverText);
        }
    }

private:
    void setupUI() {
        _timerBackground.setSize(sf::Vector2f(300.0f, 60.0f));
        _timerBackground.setFillColor(sf::Color(20, 20, 40, 200));
        _timerBackground.setOutlineColor(sf::Color(100, 100, 150, 255));
        _timerBackground.setOutlineThickness(2.0f);
        _timerBackground.setPosition(362.0f, 10.0f);
        
        _timerBar.setSize(sf::Vector2f(280.0f, 10.0f));
        _timerBar.setFillColor(sf::Color(255, 100, 100));
        _timerBar.setPosition(372.0f, 55.0f);
        
        _timerLabel.setFont(_font);
        _timerLabel.setString("TIME REMAINING:");
        _timerLabel.setCharacterSize(16);
        _timerLabel.setFillColor(sf::Color(200, 200, 200));
        _timerLabel.setPosition(380.0f, 15.0f);
        
        _timerText.setFont(_font);
        _timerText.setString("1:00");
        _timerText.setCharacterSize(24);
        _timerText.setFillColor(sf::Color(255, 255, 255));
        _timerText.setStyle(sf::Text::Bold);
        _timerText.setPosition(540.0f, 30.0f);
        
        _gameOverOverlay.setSize(sf::Vector2f(1024.0f, 768.0f));
        _gameOverOverlay.setFillColor(sf::Color(0, 0, 0, 150));
        
        _gameOverText.setFont(_font);
        _gameOverText.setString("TIME'S UP!");
        _gameOverText.setCharacterSize(72);
        _gameOverText.setFillColor(sf::Color(255, 50, 50));
        _gameOverText.setStyle(sf::Text::Bold);
        sf::FloatRect bounds = _gameOverText.getLocalBounds();
        _gameOverText.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
        _gameOverText.setPosition(512.0f, 384.0f);
    }
    
    void updateTimerDisplay() {
        int minutes = _stats.getMinutes();
        int seconds = _stats.getSeconds();
        char timeStr[16];
        snprintf(timeStr, sizeof(timeStr), "%d:%02d", minutes, seconds);
        _timerText.setString(timeStr);
        
        float progress = _stats.getProgress();
        _timerBar.setSize(sf::Vector2f(280.0f * (1.0f - progress), 10.0f));
        
        if (_stats.remainingTime <= 10.0f) {
            _timerBar.setFillColor(sf::Color(255, 0, 0));
            _timerText.setFillColor(sf::Color(255, 0, 0));
        } else if (_stats.remainingTime <= 30.0f) {
            _timerBar.setFillColor(sf::Color(255, 165, 0));
            _timerText.setFillColor(sf::Color(255, 165, 0));
        } else {
            _timerBar.setFillColor(sf::Color(100, 255, 100));
            _timerText.setFillColor(sf::Color(255, 255, 255));
        }
    }
    
    sf::Font _font;
    
    sf::RectangleShape _timerBackground;
    sf::RectangleShape _timerBar;
    sf::Text _timerLabel;
    sf::Text _timerText;
    
    sf::RectangleShape _gameOverOverlay;
    sf::Text _gameOverText;
    
    ecs::VersusStats _stats;
};

