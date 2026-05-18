#pragma once
#include <string>
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>

struct EnemySpawn {
    std::string type;           
    float spawnTime;           
    sf::Vector2f position;     
    sf::Vector2f velocity;     
    int health;
    std::string movementPattern; 
};

struct PowerUpSpawn {
    std::string type;          
    float spawnTime;
    sf::Vector2f position;
};

struct BossConfig {
    std::string type;          
    float spawnTime;
    sf::Vector2f position;
    int health;
    std::vector<std::string> attackPatterns;
};

struct LevelConfig {
    std::string name;
    std::string backgroundTexture;
    std::string backgroundMusic;
    float duration;            
    std::vector<EnemySpawn> enemies;
    std::vector<PowerUpSpawn> powerUps;
    BossConfig boss;

    static std::shared_ptr<LevelConfig> loadFromFile(const std::string& filepath);
    void saveToFile(const std::string& filepath) const;
};