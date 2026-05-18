#pragma once
#include "LevelConfig.hpp"
#include "ecs/core/Registry.hpp"
#include "ecs/utils/EntityFactory.hpp"
#include <memory>
#include <vector>

class AudioManager;

class LevelManager {
public:
    LevelManager(ecs::Registry& registry, AudioManager* audioManager = nullptr);

    bool loadLevel(const std::string& configPath);
    void update(float deltaTime);
    void reset();

    bool isLevelComplete() const { return _levelComplete; }
    bool isBossActive() const { return _bossActive; }
    float getLevelProgress() const { return _currentTime / _config->duration; }

    void spawnEnemyWave(const std::string& enemyType, int count, float interval);
    void spawnPowerUp(const std::string& type, const sf::Vector2f& position);
    void triggerBoss();

private:
    void processSpawns(float deltaTime);
    void checkLevelCompletion();
    
    ecs::Registry& _registry;
    AudioManager* _audioManager;
    std::shared_ptr<LevelConfig> _config;
    
    float _currentTime;
    bool _levelComplete;
    bool _bossActive;
    bool _bossSpawned;

    std::vector<bool> _enemiesSpawned;
    std::vector<bool> _powerUpsSpawned;
};