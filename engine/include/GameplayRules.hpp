#pragma once
#include <string>

enum class DifficultyLevel {
    EASY,
    NORMAL,
    HARD
};

enum class GameMode {
    SINGLE_PLAYER,
    COOP,
    VERSUS,
    PVP
};

struct DifficultySettings {
    float enemyHealthMultiplier {1.0f};    
    float enemySpeedMultiplier {1.0f};     
    float enemySpawnRateMultiplier {1.0f}; 
    float playerDamageMultiplier {1.0f};   
    float enemyDamageMultiplier {1.0f};    
    
    std::string name {"NORMAL"};
};

struct GameplayRules {
    DifficultyLevel difficulty {DifficultyLevel::NORMAL};
    GameMode gameMode {GameMode::SINGLE_PLAYER};
    bool friendlyFire {false};  
    bool bonusesEnabled {true}; 

    static DifficultySettings getDifficultySettings(DifficultyLevel level) {
        switch (level) {
            case DifficultyLevel::EASY:
                return {
                    0.8f,   
                    0.8f,   
                    0.8f,   
                    1.2f,   
                    0.8f,   
                    "EASY"
                };
            case DifficultyLevel::NORMAL:
                return {
                    1.0f,   
                    1.0f,
                    1.0f,
                    1.0f,
                    1.0f,
                    "NORMAL"
                };
            case DifficultyLevel::HARD:
                return {
                    1.5f,   
                    1.2f,   
                    1.3f,   
                    0.8f,   
                    1.3f,   
                    "HARD"
                };
        }
        return {};
    }
    
    DifficultySettings getCurrentDifficultySettings() const {
        return getDifficultySettings(difficulty);
    }

    float getEnemyHealth(int baseHealth) const {
        auto settings = getCurrentDifficultySettings();
        return baseHealth * settings.enemyHealthMultiplier;
    }
    
    float getEnemySpeed(float baseSpeed) const {
        auto settings = getCurrentDifficultySettings();
        return baseSpeed * settings.enemySpeedMultiplier;
    }
    
    float getEnemySpawnRate(float baseRate) const {
        auto settings = getCurrentDifficultySettings();
        return baseRate * settings.enemySpawnRateMultiplier;
    }
    
    int getPlayerDamage(int baseDamage) const {
        auto settings = getCurrentDifficultySettings();
        return static_cast<int>(baseDamage * settings.playerDamageMultiplier);
    }
    
    int getEnemyDamage(int baseDamage) const {
        auto settings = getCurrentDifficultySettings();
        return static_cast<int>(baseDamage * settings.enemyDamageMultiplier);
    }

    std::string getDifficultyName() const {
        return getCurrentDifficultySettings().name;
    }
    
    std::string getGameModeName() const {
        switch (gameMode) {
            case GameMode::SINGLE_PLAYER: return "SINGLE PLAYER";
            case GameMode::COOP: return "CO-OP";
            case GameMode::VERSUS: return "VERSUS";
            case GameMode::PVP: return "PLAYER VS PLAYER";
        }
        return "UNKNOWN";
    }
};

