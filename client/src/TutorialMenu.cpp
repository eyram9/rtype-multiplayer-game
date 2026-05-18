#include "../include/TutorialMenu.hpp"
#include <iostream>

TutorialMenu::TutorialMenu(sf::RenderWindow& window) 
    : _window(window), _currentStepIndex(0), _selectedAction(AppState::TUTORIAL), 
      _selectedButtonIndex(0), _animationTimer(0.0f), _showHighlight(true) {

    if (!_font.loadFromFile("assets/fonts/Breaking Road.ttf")) {
        std::cerr << "Warning: Could not load Breaking Road font for tutorial, using default" << std::endl;
    }
    
    setupSteps();
    setupUI();
    setupButtons();
    updateDisplay();
}

void TutorialMenu::setupSteps() {
    _steps = {
        {
            "DEPLACEMENT",
            "Deplacez votre vaisseau dans l'espace",
            "FLECHES ou WASD pour vous deplacer",
            sf::Color(70, 130, 180) 
        },
        {
            "TIRE",
            "Tirez sur les ennemis pour les eliminer",
            "ESPACE pour tirer",
            sf::Color(220, 20, 60) 
        },
        {
            "FORCE POD",
            "Activez votre Force Pod pour plus de puissance!",
            "F: Activer/Desactiver\nB: Avant ↔ Arrière\nD: Detacher/Re-attacher",
            sf::Color(50, 205, 50) 
        },
        {
            "MISSILES CHARGES",
            "Tirez des missiles super-charges devastateurs!",
            "CTRL/SHIFT: Lancer un missile super-charge\n(Chargez d'abord avec le Force Pod!)",
            sf::Color(255, 165, 0) 
        },
        {
            "OBJECTIF",
            "Eliminatez les ennemis et survivez!",
            "Survie: Eliminatez 15 ennemis pour affronter le BOSS\nDefiez le Dobkeratops pour avancer!",
            sf::Color(186, 85, 211) 
        }
    };
}

void TutorialMenu::setupUI() {
    
    _titleText.setString("TUTORIEL");
    _titleText.setFont(_font);
    _titleText.setCharacterSize(64);
    _titleText.setFillColor(sf::Color::White);
    _titleText.setStyle(sf::Text::Bold);
    
    sf::FloatRect titleBounds = _titleText.getLocalBounds();
    _titleText.setPosition((1024 - titleBounds.width) / 2.0f, 50.0f);

    _stepTitleText.setFont(_font);
    _stepTitleText.setCharacterSize(48);
    _stepTitleText.setStyle(sf::Text::Bold);
    
    _stepDescriptionText.setFont(_font);
    _stepDescriptionText.setCharacterSize(28);
    
    _stepControlsText.setFont(_font);
    _stepControlsText.setCharacterSize(24);
    _stepControlsText.setFillColor(sf::Color(255, 215, 0)); 

    _stepBackground.setSize(sf::Vector2f(900.0f, 350.0f));
    _stepBackground.setOutlineThickness(3.0f);
}

void TutorialMenu::setupButtons() {
    float windowWidth = 1024.0f;
    float startY = 550.0f;

    _prevButton = std::make_shared<Button>();
    _prevButton->setPosition(150.0f, startY);
    _prevButton->setSize(160.0f, 50.0f);
    _prevButton->setText("< PRECEDENT");
    _prevButton->setColors(sf::Color(100, 100, 100), sf::Color(150, 150, 150), sf::Color::White);
    _buttons.push_back(_prevButton);

    _startButton = std::make_shared<Button>();
    _startButton->setPosition(350.0f, startY);
    _startButton->setSize(200.0f, 60.0f);
    _startButton->setText("JOUER");
    _startButton->setColors(sf::Color(50, 205, 50), sf::Color(60, 230, 60), sf::Color::White);
    _buttons.push_back(_startButton);

    _backButton = std::make_shared<Button>();
    _backButton->setPosition(590.0f, startY);
    _backButton->setSize(160.0f, 50.0f);
    _backButton->setText("RETOUR");
    _backButton->setColors(sf::Color(100, 100, 100), sf::Color(150, 150, 150), sf::Color::White);
    _buttons.push_back(_backButton);

    _nextButton = std::make_shared<Button>();
    _nextButton->setPosition(790.0f, startY);
    _nextButton->setSize(160.0f, 50.0f);
    _nextButton->setText("SUIVANT >");
    _nextButton->setColors(sf::Color(100, 100, 100), sf::Color(150, 150, 150), sf::Color::White);
    _buttons.push_back(_nextButton);
    
    _buttons[_selectedButtonIndex]->setHighlighted(true);
}

void TutorialMenu::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code) {
            case sf::Keyboard::Left:
                previousStep();
                break;
            case sf::Keyboard::Right:
                nextStep();
                break;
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
                    previousStep();
                } else if (_selectedButtonIndex == 1) {
                    onStartClicked();
                } else if (_selectedButtonIndex == 2) {
                    onBackClicked();
                } else if (_selectedButtonIndex == 3) {
                    nextStep();
                }
                break;
            case sf::Keyboard::Escape:
                onBackClicked();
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
                    
                    if (i == 0) previousStep();
                    else if (i == 1) onStartClicked();
                    else if (i == 2) onBackClicked();
                    else if (i == 3) nextStep();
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

void TutorialMenu::update(float deltaTime) {
    for (auto& button : _buttons) {
        button->update(deltaTime);
    }

    _animationTimer += deltaTime;
    if (_animationTimer >= 1.0f) {
        _animationTimer = 0.0f;
        _showHighlight = !_showHighlight;
    }
}

void TutorialMenu::draw() {
    _window.clear(sf::Color(20, 30, 50));
    
    _window.draw(_titleText);
    
    drawStepInfo();
    
    for (auto& button : _buttons) {
        button->draw(_window);
    }

    sf::Text pageText;
    pageText.setFont(_font);
    pageText.setCharacterSize(24);
    pageText.setFillColor(sf::Color::White);
    pageText.setString(std::to_string(_currentStepIndex + 1) + " / " + std::to_string(_steps.size()));
    sf::FloatRect pageBounds = pageText.getLocalBounds();
    pageText.setPosition((1024 - pageBounds.width) / 2.0f, 500.0f);
    _window.draw(pageText);
}

void TutorialMenu::drawStepInfo() {
    if (_steps.empty() || _currentStepIndex >= _steps.size()) return;
    
    const TutorialStep& step = _steps[_currentStepIndex];

    _stepBackground.setPosition(62.0f, 150.0f);
    _stepBackground.setFillColor(sf::Color(30, 40, 60, 200));
    _stepBackground.setOutlineColor(step.stepColor);
    _window.draw(_stepBackground);

    _stepTitleText.setString(step.title);
    _stepTitleText.setFillColor(step.stepColor);
    sf::FloatRect titleBounds = _stepTitleText.getLocalBounds();
    _stepTitleText.setPosition((1024 - titleBounds.width) / 2.0f, 180.0f);
    _window.draw(_stepTitleText);

    _stepDescriptionText.setString(step.description);
    _stepDescriptionText.setFillColor(sf::Color::White);
    sf::FloatRect descBounds = _stepDescriptionText.getLocalBounds();
    _stepDescriptionText.setPosition((1024 - descBounds.width) / 2.0f, 250.0f);
    _window.draw(_stepDescriptionText);

    _stepControlsText.setString(step.controls);
    sf::FloatRect controlsBounds = _stepControlsText.getLocalBounds();
    _stepControlsText.setPosition((1024 - controlsBounds.width) / 2.0f, 320.0f);
    _window.draw(_stepControlsText);

    if (_showHighlight) {
        sf::RectangleShape highlight;
        highlight.setSize(sf::Vector2f(40.0f, 40.0f));
        highlight.setFillColor(sf::Color(255, 255, 0, 100));
        highlight.setPosition(
            _stepTitleText.getPosition().x - 50.0f,
            _stepTitleText.getPosition().y + 15.0f
        );
        _window.draw(highlight);
    }
}

void TutorialMenu::nextStep() {
    if (_currentStepIndex < _steps.size() - 1) {
        _currentStepIndex++;
        updateDisplay();
    }
}

void TutorialMenu::previousStep() {
    if (_currentStepIndex > 0) {
        _currentStepIndex--;
        updateDisplay();
    }
}

void TutorialMenu::onStartClicked() {
    std::cout << "Demarrer depuis le tutoriel!" << std::endl;
    _selectedAction = AppState::PLAYING;
}

void TutorialMenu::onBackClicked() {
    std::cout << "Retour au menu principal" << std::endl;
    _selectedAction = AppState::MAIN_MENU;
}

void TutorialMenu::updateDisplay() {
    
    _animationTimer = 0.0f;
    _showHighlight = true;
}

