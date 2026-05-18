#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "components/Button.hpp"
#include "GameState.hpp"

class MainMenu {
public:
    MainMenu(sf::RenderWindow& window);
    ~MainMenu() = default;
    
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void draw();
    
    AppState getSelectedAction() const { return _selectedAction; }
    void resetAction() { _selectedAction = AppState::MAIN_MENU; }

private:
    void setupButtons();
    void setupBackground();
    void onPlayClicked();
    void onTutorialClicked();
    void onSettingsClicked();
    void onExitClicked();

private:
    sf::RenderWindow& _window;
    sf::Sprite _backgroundSprite;
    sf::Texture _backgroundTexture;
    sf::Font _font;
    sf::Text _titleText;
    
    std::vector<std::shared_ptr<Button>> _buttons;
    std::shared_ptr<Button> _playButton;
    std::shared_ptr<Button> _tutorialButton;
    std::shared_ptr<Button> _settingsButton;
    std::shared_ptr<Button> _exitButton;
    
    AppState _selectedAction;
    int _selectedButtonIndex;
}; 