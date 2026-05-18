#pragma once
#include <SFML/Graphics.hpp>
#include "LevelConfig.hpp"
#include <memory>

class SimpleLevelEditor {
public:
    SimpleLevelEditor(sf::RenderWindow& window);
    
    void update(float deltaTime);
    void handleEvent(const sf::Event& event);
    void render();

    void addEnemySpawn(const std::string& type, float time, sf::Vector2f pos);
    void addPowerUpSpawn(const std::string& type, float time, sf::Vector2f pos);
    void setBossConfig(const std::string& type, float time, int health);
    
    void saveLevel(const std::string& filename);
    void loadLevel(const std::string& filename);
    void newLevel();

private:
    sf::RenderWindow& _window;
    std::shared_ptr<LevelConfig> _currentLevel;

    sf::Font _font;
    sf::Text _instructions;
    sf::RectangleShape _timeline;

    std::string _selectedEnemyType = "basic";
    std::string _selectedPowerUp = "force";
    bool _placingEnemy = false;
    bool _placingPowerUp = false;
    float _currentTime = 0.0f;
    
    void renderTimeline();
    void renderInstructions();
    void handleMouseClick(sf::Vector2f mousePos);
    void renderLevelElements();
    void renderPlacementPreview();
};