#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include "../MusicManager.hpp"

class MusicWidget {
public:
    MusicWidget(sf::RenderWindow& window, MusicManager* musicManager);
    ~MusicWidget() = default;
    
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void draw();
    
    void setPosition(const sf::Vector2f& position);
    void setVisible(bool visible) { _visible = visible; }
    bool isVisible() const { return _visible; }

private:
    void setupUI();
    void updateTrackInfo();
    bool isMouseOverButton(const sf::Vector2f& mousePos, const sf::FloatRect& buttonBounds);
    
private:
    sf::RenderWindow& _window;
    MusicManager* _musicManager;

    sf::RectangleShape _background;
    sf::Font _font;

    sf::Text _trackTitleText;
    sf::Text _trackInfoText;

    sf::RectangleShape _prevButton;
    sf::RectangleShape _nextButton;
    sf::RectangleShape _shuffleButton;
    
    sf::Text _prevText;
    sf::Text _nextText;
    sf::Text _shuffleText;

    bool _visible;
    sf::Vector2f _position;

    sf::Color _buttonColor;
    sf::Color _buttonHoverColor;
    sf::Color _buttonActiveColor;

    float _animationTimer;
    bool _isHoverPrev;
    bool _isHoverNext;
    bool _isHoverShuffle;

    static constexpr float WIDGET_WIDTH = 600.0f;
    static constexpr float WIDGET_HEIGHT = 80.0f;
    static constexpr float BUTTON_SIZE = 40.0f;
    static constexpr float BUTTON_SPACING = 10.0f;
};

