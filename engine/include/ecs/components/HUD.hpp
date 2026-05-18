#pragma once
#include <SFML/Graphics.hpp>
#include <string>

struct HUD {
    
    int score = 0;
    int lives = 3;
    int health = 100;
    int maxHealth = 100;

    bool hasForce = false;
    bool forceAttachedFront = true;  
    bool forceDetached = false;      
    float forceChargeLevel = 0.0f;   

    bool hasSpeedBoost = false;
    float speedBoostTimer = 0.0f;

    bool showBossHealth = false;
    int bossHealth = 0;
    int bossMaxHealth = 0;
    std::string bossName = "";

    std::string levelName = "";
    float levelProgress = 0.0f;  

    sf::Font font;
    sf::Text scoreText;
    sf::Text livesText;
    sf::Text levelText;

    sf::RectangleShape healthBarBg;
    sf::RectangleShape healthBarFill;

    sf::CircleShape forceIndicator;
    sf::RectangleShape forceChargeBar;
    sf::RectangleShape forceChargeFill;

    sf::RectangleShape bossHealthBarBg;
    sf::RectangleShape bossHealthBarFill;
    sf::Text bossNameText;
    
    void initialize();
    void updatePositions(float windowWidth, float windowHeight);
    void updateValues(int newScore, int newLives, int newHealth);
    void updateForceStatus(bool attached, bool front, float charge);
    void updateBossHealth(const std::string& name, int current, int maximum);
    void setLevelInfo(const std::string& name, float progress);

    void render(sf::RenderWindow& window);
    void renderForceEffects(sf::RenderWindow& window);
    void renderBossEffects(sf::RenderWindow& window);
};