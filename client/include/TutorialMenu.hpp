#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <string>
#include "components/Button.hpp"
#include "GameState.hpp"

struct TutorialStep {
    std::string title;
    std::string description;
    std::string controls;  
    sf::Color stepColor {sf::Color::Cyan};
};

class TutorialMenu {
public:
    TutorialMenu(sf::RenderWindow& window);
    ~TutorialMenu() = default;
    
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void draw();
    
    AppState getSelectedAction() const { return _selectedAction; }
    void resetAction() { _selectedAction = AppState::TUTORIAL; }

private:
    void setupSteps();
    void setupUI();
    void setupButtons();
    void nextStep();
    void previousStep();
    void onStartClicked();
    void onBackClicked();
    
    void updateDisplay();
    void drawStepInfo();

private:
    sf::RenderWindow& _window;
    sf::Font _font;
    sf::Text _titleText;

    std::vector<TutorialStep> _steps;
    size_t _currentStepIndex {0};

    std::vector<std::shared_ptr<Button>> _buttons;
    std::shared_ptr<Button> _startButton;
    std::shared_ptr<Button> _backButton;
    std::shared_ptr<Button> _nextButton;
    std::shared_ptr<Button> _prevButton;

    sf::Text _stepTitleText;
    sf::Text _stepDescriptionText;
    sf::Text _stepControlsText;
    sf::RectangleShape _stepBackground;
    
    AppState _selectedAction {AppState::TUTORIAL};
    int _selectedButtonIndex {0};

    float _animationTimer {0.0f};
    bool _showHighlight {true};
};

