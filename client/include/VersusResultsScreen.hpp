#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include "../../engine/include/ecs/components/VersusStats.hpp"
#include "GameState.hpp"

class VersusResultsScreen {
public:
    VersusResultsScreen(sf::RenderWindow& window) 
        : _window(window), _nextAction(AppState::GAME_OVER), _localPlayerId(-1), _autoReturnTimer(0.0f) {

        if (!_font.loadFromFile("assets/fonts/arial.ttf")) {
            std::cerr << "Failed to load font for versus results screen" << std::endl;
        }
        
        setupUI();
    }
    
    void setResults(const ecs::VersusStats& stats, int localPlayerId) {
        _stats = stats;
        _localPlayerId = localPlayerId;
        _autoReturnTimer = 0.0f;  
        updateResultsDisplay();
    }
    
    void handleEvent(const sf::Event& event) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape ||
                event.key.code == sf::Keyboard::Return ||
                event.key.code == sf::Keyboard::Space) {
                _nextAction = AppState::MAIN_MENU;
            }
        }
        
        if (event.type == sf::Event::MouseButtonPressed) {
            _nextAction = AppState::MAIN_MENU;
        }
    }
    
    void update(float deltaTime) {
        _animationTime += deltaTime;
        
        _autoReturnTimer += deltaTime;
        if (_autoReturnTimer >= 10.0f) {
            _nextAction = AppState::MAIN_MENU;
        }
        
        int remainingSeconds = static_cast<int>(10.0f - _autoReturnTimer);
        if (remainingSeconds < 0) remainingSeconds = 0;
        _promptText.setString("Retour au menu dans " + std::to_string(remainingSeconds) + " secondes...");
        sf::FloatRect promptBounds = _promptText.getLocalBounds();
        _promptText.setOrigin(promptBounds.width / 2.0f, promptBounds.height / 2.0f);
        _promptText.setPosition(_window.getSize().x / 2.0f, _window.getSize().y - 50.0f);
        
        float pulse = 0.5f + 0.5f * std::sin(_animationTime * 3.0f);
        sf::Uint8 alpha = static_cast<sf::Uint8>(150 + pulse * 105);
        _resultText.setFillColor(sf::Color(_resultText.getFillColor().r, _resultText.getFillColor().g, _resultText.getFillColor().b, alpha));
    }
    
    void draw() {
        _window.draw(_backgroundOverlay);
        _window.draw(_resultText);
        _window.draw(_killsText);
        _window.draw(_promptText);
    }
    
    AppState getNextAction() const {
        return _nextAction;
    }
    
    void resetAction() {
        _nextAction = AppState::GAME_OVER;
    }

private:
    void setupUI() {
        const float centerX = _window.getSize().x / 2.0f;
        
        _backgroundOverlay.setSize(sf::Vector2f(_window.getSize().x, _window.getSize().y));
        _backgroundOverlay.setFillColor(sf::Color(0, 0, 20, 230));
        
        _resultText.setFont(_font);
        _resultText.setCharacterSize(120);
        _resultText.setStyle(sf::Text::Bold);
        
        _killsText.setFont(_font);
        _killsText.setCharacterSize(36);
        _killsText.setFillColor(sf::Color(200, 200, 200));
        
        _promptText.setFont(_font);
        _promptText.setString("Retour au menu dans 10 secondes...");
        _promptText.setCharacterSize(20);
        _promptText.setFillColor(sf::Color(150, 150, 150));
        sf::FloatRect promptBounds = _promptText.getLocalBounds();
        _promptText.setOrigin(promptBounds.width / 2.0f, promptBounds.height / 2.0f);
        _promptText.setPosition(centerX, _window.getSize().y - 50.0f);
    }
    
    void updateResultsDisplay() {
        const float centerX = _window.getSize().x / 2.0f;
        const float centerY = _window.getSize().y / 2.0f;
        
        int localKills = _stats.getKills(_localPlayerId);
        bool isWinner = (_stats.winnerId == _localPlayerId && !_stats.isDraw);
        
        if (_stats.isDraw) {
            _resultText.setString("DRAW");
            _resultText.setFillColor(sf::Color(255, 255, 0));
        } else if (isWinner) {
            _resultText.setString("WINNER");
            _resultText.setFillColor(sf::Color(0, 255, 0));
        } else {
            _resultText.setString("LOSER");
            _resultText.setFillColor(sf::Color(255, 0, 0));
        }
        
        sf::FloatRect resultBounds = _resultText.getLocalBounds();
        _resultText.setOrigin(resultBounds.width / 2.0f, resultBounds.height / 2.0f);
        _resultText.setPosition(centerX, centerY - 80.0f);
        
        _killsText.setString(std::to_string(localKills) + " KILLS");
        sf::FloatRect killsBounds = _killsText.getLocalBounds();
        _killsText.setOrigin(killsBounds.width / 2.0f, killsBounds.height / 2.0f);
        _killsText.setPosition(centerX, centerY + 50.0f);
    }
    
    sf::RenderWindow& _window;
    sf::Font _font;
    
    sf::RectangleShape _backgroundOverlay;
    sf::Text _resultText;
    sf::Text _killsText;
    sf::Text _promptText;
    
    ecs::VersusStats _stats;
    int _localPlayerId;
    AppState _nextAction;
    float _animationTime {0.0f};
    float _autoReturnTimer;
};

