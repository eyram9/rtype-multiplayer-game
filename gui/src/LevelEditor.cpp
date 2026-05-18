#include "LevelEditor.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream>
#include <json/json.h>
#include "LevelConfig.hpp"

SimpleLevelEditor::SimpleLevelEditor(sf::RenderWindow& window) 
    : _window(window), _currentTime(0.0f), _placingEnemy(false), _placingPowerUp(false) {

    if (!_font.loadFromFile("assets/fonts/Breaking Road.ttf")) {
        std::cerr << "Failed to load font for LevelEditor" << std::endl;
    }

    _instructions.setFont(_font);
    _instructions.setCharacterSize(16);
    _instructions.setFillColor(sf::Color::White);
    _instructions.setString(
        "Level Editor Controls:\n"
        "Left Click - Place enemy/powerup\n"
        "Right Click - Remove element\n"
        "E - Toggle enemy placement\n"
        "P - Toggle powerup placement\n"
        "B - Set boss configuration\n"
        "S - Save level\n"
        "L - Load level\n"
        "N - New level\n"
        "Space - Play/Pause timeline\n"
        "Arrow Keys - Navigate timeline"
    );
    _instructions.setPosition(10, 10);

    _timeline.setFillColor(sf::Color(100, 100, 100, 150));
    _timeline.setSize(sf::Vector2f(800, 30));
    _timeline.setPosition(100, 600);

    newLevel();
    
    std::cout << "Level Editor initialized" << std::endl;
}

void SimpleLevelEditor::update(float deltaTime) {
    
    static bool playing = false;
    if (playing) {
        _currentTime += deltaTime;
    }

    std::string modeText = _placingEnemy ? "ENEMY MODE" : 
                          _placingPowerUp ? "POWERUP MODE" : "SELECT MODE";
    
    std::string instructions = "Level Editor Controls:\n"
                              "Mode: " + modeText + "\n"
                              "Time: " + std::to_string(static_cast<int>(_currentTime)) + "s\n"
                              "Left Click - Place element\n"
                              "Right Click - Remove element\n"
                              "E - Enemy mode\n"
                              "P - Powerup mode\n"
                              "B - Boss config\n"
                              "S - Save\n"
                              "L - Load\n"
                              "N - New level";
    
    _instructions.setString(instructions);
}

void SimpleLevelEditor::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code) {
            case sf::Keyboard::E:
                _placingEnemy = !_placingEnemy;
                _placingPowerUp = false;
                std::cout << "Enemy placement mode: " << (_placingEnemy ? "ON" : "OFF") << std::endl;
                break;
                
            case sf::Keyboard::P:
                _placingPowerUp = !_placingPowerUp;
                _placingEnemy = false;
                std::cout << "Powerup placement mode: " << (_placingPowerUp ? "ON" : "OFF") << std::endl;
                break;
                
            case sf::Keyboard::B:
                setBossConfig("dobkeratops", _currentTime, 1000);
                std::cout << "Boss configured at time " << _currentTime << "s" << std::endl;
                break;
                
            case sf::Keyboard::S:
                saveLevel("assets/levels/edited_level.json");
                break;
                
            case sf::Keyboard::L:
                loadLevel("assets/levels/edited_level.json");
                break;
                
            case sf::Keyboard::N:
                newLevel();
                break;
                
            case sf::Keyboard::Space:
                
                break;
                
            case sf::Keyboard::Left:
                _currentTime = std::max(0.0f, _currentTime - 1.0f);
                break;
                
            case sf::Keyboard::Right:
                _currentTime += 1.0f;
                break;
                
            default:
                break;
        }
    }
    
    if (event.type == sf::Event::MouseButtonPressed) {
        sf::Vector2f mousePos = _window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        handleMouseClick(mousePos);
    }
}

void SimpleLevelEditor::render() {
    
    _window.clear(sf::Color(20, 30, 50));

    _window.draw(_instructions);

    _window.draw(_timeline);

    sf::RectangleShape cursor(sf::Vector2f(2, 30));
    cursor.setFillColor(sf::Color::Red);
    float cursorX = 100 + (_currentTime / 60.0f) * 800; 
    cursor.setPosition(cursorX, 600);
    _window.draw(cursor);

    renderLevelElements();

    if (_placingEnemy || _placingPowerUp) {
        renderPlacementPreview();
    }
}

void SimpleLevelEditor::addEnemySpawn(const std::string& type, float time, sf::Vector2f pos) {
    if (!_currentLevel) return;
    
    EnemySpawn spawn;
    spawn.type = type;
    spawn.spawnTime = time;
    spawn.position = pos;
    spawn.velocity = sf::Vector2f(-100, 0); 
    spawn.health = 50; 
    spawn.movementPattern = "straight"; 
    
    _currentLevel->enemies.push_back(spawn);
    
    std::cout << "Added " << type << " enemy at (" << pos.x << ", " << pos.y << ") at time " << time << "s" << std::endl;
}

void SimpleLevelEditor::addPowerUpSpawn(const std::string& type, float time, sf::Vector2f pos) {
    if (!_currentLevel) return;
    
    PowerUpSpawn spawn;
    spawn.type = type;
    spawn.spawnTime = time;
    spawn.position = pos;
    
    _currentLevel->powerUps.push_back(spawn);
    
    std::cout << "Added " << type << " powerup at (" << pos.x << ", " << pos.y << ") at time " << time << "s" << std::endl;
}

void SimpleLevelEditor::setBossConfig(const std::string& type, float time, int health) {
    if (!_currentLevel) return;
    
    _currentLevel->boss.type = type;
    _currentLevel->boss.spawnTime = time;
    _currentLevel->boss.position = sf::Vector2f(800, 300); 
    _currentLevel->boss.health = health;
    _currentLevel->boss.attackPatterns = {"phase1", "phase2", "phase3"}; 
    
    std::cout << "Boss configured: " << type << " at time " << time << "s with " << health << " HP" << std::endl;
}

void SimpleLevelEditor::saveLevel(const std::string& filename) {
    if (!_currentLevel) {
        std::cerr << "No level to save" << std::endl;
        return;
    }
    
    _currentLevel->saveToFile(filename);
    std::cout << "Level saved to " << filename << std::endl;
}

void SimpleLevelEditor::loadLevel(const std::string& filename) {
    _currentLevel = LevelConfig::loadFromFile(filename);
    if (_currentLevel) {
        std::cout << "Level loaded from " << filename << std::endl;
    } else {
        std::cerr << "Failed to load level from " << filename << std::endl;
    }
}

void SimpleLevelEditor::newLevel() {
    _currentLevel = std::make_shared<LevelConfig>();
    _currentLevel->name = "New Level";
    _currentLevel->backgroundTexture = "assets/textures/back1.jpg";
    _currentLevel->backgroundMusic = "assets/music/game-background-sound-342336.ogg";
    _currentLevel->duration = 60.0f; 
    
    std::cout << "New level created" << std::endl;
}

void SimpleLevelEditor::renderTimeline() {
    
    sf::RectangleShape timelineBg(sf::Vector2f(800, 30));
    timelineBg.setFillColor(sf::Color(50, 50, 50, 200));
    timelineBg.setPosition(100, 600);
    _window.draw(timelineBg);

    for (int i = 0; i <= 6; ++i) {
        sf::RectangleShape marker(sf::Vector2f(1, 30));
        marker.setFillColor(sf::Color::White);
        marker.setPosition(100 + i * 133.33f, 600);
        _window.draw(marker);

        sf::Text timeLabel(std::to_string(i * 10), _font, 12);
        timeLabel.setFillColor(sf::Color::White);
        timeLabel.setPosition(100 + i * 133.33f - 10, 635);
        _window.draw(timeLabel);
    }
}

void SimpleLevelEditor::renderInstructions() {
    _window.draw(_instructions);
}

void SimpleLevelEditor::handleMouseClick(sf::Vector2f mousePos) {
    
    if (_timeline.getGlobalBounds().contains(mousePos)) {
        float timelineX = mousePos.x - 100;
        _currentTime = (timelineX / 800.0f) * 60.0f; 
        return;
    }

    if (_placingEnemy) {
        addEnemySpawn(_selectedEnemyType, _currentTime, mousePos);
    } else if (_placingPowerUp) {
        addPowerUpSpawn(_selectedPowerUp, _currentTime, mousePos);
    }
}

void SimpleLevelEditor::renderLevelElements() {
    if (!_currentLevel) return;

    for (const auto& enemy : _currentLevel->enemies) {
        sf::CircleShape enemyMarker(10);
        enemyMarker.setFillColor(sf::Color::Red);
        enemyMarker.setPosition(enemy.position.x - 10, enemy.position.y - 10);
        _window.draw(enemyMarker);

        sf::Text typeLabel(enemy.type, _font, 10);
        typeLabel.setFillColor(sf::Color::White);
        typeLabel.setPosition(enemy.position.x - 15, enemy.position.y + 15);
        _window.draw(typeLabel);
    }

    for (const auto& powerup : _currentLevel->powerUps) {
        sf::CircleShape powerupMarker(8);
        powerupMarker.setFillColor(sf::Color::Yellow);
        powerupMarker.setPosition(powerup.position.x - 8, powerup.position.y - 8);
        _window.draw(powerupMarker);

        sf::Text typeLabel(powerup.type, _font, 10);
        typeLabel.setFillColor(sf::Color::White);
        typeLabel.setPosition(powerup.position.x - 10, powerup.position.y + 12);
        _window.draw(typeLabel);
    }

    if (_currentLevel->boss.health > 0) {
        sf::RectangleShape bossMarker(sf::Vector2f(40, 40));
        bossMarker.setFillColor(sf::Color::Magenta);
        bossMarker.setPosition(_currentLevel->boss.position.x - 20, _currentLevel->boss.position.y - 20);
        _window.draw(bossMarker);

        sf::Text bossLabel(_currentLevel->boss.type, _font, 12);
        bossLabel.setFillColor(sf::Color::White);
        bossLabel.setPosition(_currentLevel->boss.position.x - 20, _currentLevel->boss.position.y + 25);
        _window.draw(bossLabel);
    }
}

void SimpleLevelEditor::renderPlacementPreview() {
    sf::Vector2i mousePos = sf::Mouse::getPosition(_window);
    sf::Vector2f worldPos = _window.mapPixelToCoords(mousePos);
    
    if (_placingEnemy) {
        sf::CircleShape preview(10);
        preview.setFillColor(sf::Color(255, 0, 0, 128));
        preview.setPosition(worldPos.x - 10, worldPos.y - 10);
        _window.draw(preview);
    } else if (_placingPowerUp) {
        sf::CircleShape preview(8);
        preview.setFillColor(sf::Color(255, 255, 0, 128));
        preview.setPosition(worldPos.x - 8, worldPos.y - 8);
        _window.draw(preview);
    }
}
