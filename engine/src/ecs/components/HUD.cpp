#include "ecs/components/HUD.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>

void HUD::initialize() {
    
    if (!font.loadFromFile("assets/fonts/Breaking Road.ttf")) {
        std::cerr << "Failed to load HUD font" << std::endl;
        return;
    }

    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setString("Score: 0");
    
    livesText.setFont(font);
    livesText.setCharacterSize(24);
    livesText.setFillColor(sf::Color::White);
    livesText.setString("Lives: 3");
    
    levelText.setFont(font);
    levelText.setCharacterSize(20);
    levelText.setFillColor(sf::Color::White);
    levelText.setString("Level: 1");

    healthBarBg.setFillColor(sf::Color(50, 50, 50, 200));
    healthBarBg.setSize(sf::Vector2f(200, 20));
    
    healthBarFill.setFillColor(sf::Color::Red);
    healthBarFill.setSize(sf::Vector2f(200, 20));

    forceIndicator.setFillColor(sf::Color::Green);
    forceIndicator.setRadius(25);
    forceIndicator.setOutlineColor(sf::Color::White);
    forceIndicator.setOutlineThickness(2);

    forceChargeBar.setFillColor(sf::Color(50, 50, 50, 200));
    forceChargeBar.setSize(sf::Vector2f(50, 10));
    
    forceChargeFill.setFillColor(sf::Color::Yellow);
    forceChargeFill.setSize(sf::Vector2f(0, 10));

    bossHealthBarBg.setFillColor(sf::Color(50, 50, 50, 200));
    bossHealthBarBg.setSize(sf::Vector2f(600, 30));
    
    bossHealthBarFill.setFillColor(sf::Color(255, 69, 0)); 
    bossHealthBarFill.setSize(sf::Vector2f(600, 30));
    
    bossNameText.setFont(font);
    bossNameText.setCharacterSize(24);
    bossNameText.setFillColor(sf::Color(255, 69, 0));
    bossNameText.setString("");
    
    std::cout << "HUD initialized successfully" << std::endl;
}

void HUD::updatePositions(float windowWidth, float windowHeight) {
    
    float margin = 20.0f;

    scoreText.setPosition(margin, margin);
    livesText.setPosition(margin, margin + 30);
    healthBarBg.setPosition(margin, margin + 60);
    healthBarFill.setPosition(margin, margin + 60);

    float rightMargin = windowWidth - 70;
    forceIndicator.setPosition(rightMargin, margin);
    forceChargeBar.setPosition(rightMargin, margin + 60);
    forceChargeFill.setPosition(rightMargin, margin + 60);

    float centerX = (windowWidth - 600) / 2.0f;
    bossHealthBarBg.setPosition(centerX, margin + 50);
    bossHealthBarFill.setPosition(centerX, margin + 50);
    bossNameText.setPosition(centerX, margin);

    levelText.setPosition(margin, windowHeight - 30);
}

void HUD::updateValues(int newScore, int newLives, int newHealth) {
    score = newScore;
    lives = newLives;
    health = newHealth;

    scoreText.setString("Score: " + std::to_string(score));
    livesText.setString("Lives: " + std::to_string(lives));

    float healthPercent = static_cast<float>(health) / maxHealth;
    float barWidth = 200.0f * healthPercent;
    healthBarFill.setSize(sf::Vector2f(barWidth, 20));

    if (healthPercent > 0.6f) {
        healthBarFill.setFillColor(sf::Color::Green);
    } else if (healthPercent > 0.3f) {
        healthBarFill.setFillColor(sf::Color::Yellow);
    } else {
        healthBarFill.setFillColor(sf::Color::Red);
    }
}

void HUD::updateForceStatus(bool attached, bool front, float charge) {
    hasForce = true;
    forceAttachedFront = front;
    forceDetached = !attached;
    forceChargeLevel = charge;

    if (attached) {
        if (front) {
            
            forceIndicator.setFillColor(sf::Color(0, 255, 0, 255));
            forceIndicator.setOutlineColor(sf::Color::White);
        } else {
            
            forceIndicator.setFillColor(sf::Color(0, 200, 255, 255));
            forceIndicator.setOutlineColor(sf::Color::Cyan);
        }
    } else {
        
        forceIndicator.setFillColor(sf::Color(255, 200, 0, 255));
        forceIndicator.setOutlineColor(sf::Color::Yellow);
    }

    float chargeWidth = 50.0f * charge;
    forceChargeFill.setSize(sf::Vector2f(chargeWidth, 10));

    if (charge > 0.8f) {
        
        forceChargeFill.setFillColor(sf::Color(255, 0, 0, 255));
    } else if (charge > 0.5f) {
        
        forceChargeFill.setFillColor(sf::Color(255, 165, 0, 255));
    } else {
        
        forceChargeFill.setFillColor(sf::Color::Yellow);
    }
}

void HUD::updateBossHealth(const std::string& name, int current, int maximum) {
    bossName = name;
    bossHealth = current;
    bossMaxHealth = maximum;
    showBossHealth = true;

    bossNameText.setString(bossName);

    sf::FloatRect textBounds = bossNameText.getLocalBounds();
    float centerX = (600 - textBounds.width) / 2.0f;
    bossNameText.setPosition(bossNameText.getPosition().x + centerX, bossNameText.getPosition().y);

    float healthPercent = static_cast<float>(bossHealth) / bossMaxHealth;
    float barWidth = 600.0f * healthPercent;
    bossHealthBarFill.setSize(sf::Vector2f(barWidth, 30));

    if (healthPercent > 0.75f) {
        bossHealthBarFill.setFillColor(sf::Color(255, 69, 0)); 
    } else if (healthPercent > 0.5f) {
        bossHealthBarFill.setFillColor(sf::Color(255, 140, 0)); 
    } else if (healthPercent > 0.25f) {
        bossHealthBarFill.setFillColor(sf::Color(255, 215, 0)); 
    } else {
        bossHealthBarFill.setFillColor(sf::Color::Yellow); 
    }
}

void HUD::setLevelInfo(const std::string& name, float progress) {
    levelName = name;
    levelProgress = progress;

    levelText.setString("Level: " + levelName + " (" + 
                      std::to_string(static_cast<int>(progress * 100)) + "%)");
}

void HUD::render(sf::RenderWindow& window) {
    
    window.draw(scoreText);
    window.draw(livesText);
    window.draw(levelText);

    window.draw(healthBarBg);
    window.draw(healthBarFill);

    if (hasForce) {
        window.draw(forceIndicator);
        window.draw(forceChargeBar);
        window.draw(forceChargeFill);

        renderForceEffects(window);
    }

    if (showBossHealth) {
        window.draw(bossHealthBarBg);
        window.draw(bossHealthBarFill);
        window.draw(bossNameText);

        renderBossEffects(window);
    }
}

void HUD::renderForceEffects(sf::RenderWindow& window) {
    
    if (forceChargeLevel > 0.8f) {
        static float pulseTime = 0.0f;
        pulseTime += 0.016f; 
        
        float pulseScale = 1.0f + 0.2f * std::sin(pulseTime * 10.0f);
        forceIndicator.setScale(pulseScale, pulseScale);
    } else {
        forceIndicator.setScale(1.0f, 1.0f);
    }

    if (forceDetached) {
        
        sf::CircleShape glow(30);
        glow.setFillColor(sf::Color(255, 255, 0, 50));
        glow.setPosition(forceIndicator.getPosition().x - 5, forceIndicator.getPosition().y - 5);
        window.draw(glow);
    }
}

void HUD::renderBossEffects(sf::RenderWindow& window) {
    
    if (static_cast<float>(bossHealth) / bossMaxHealth < 0.25f) {
        static float pulseTime = 0.0f;
        pulseTime += 0.016f;
        
        float pulseAlpha = 150 + 105 * std::sin(pulseTime * 8.0f);
        bossHealthBarFill.setFillColor(sf::Color(
            bossHealthBarFill.getFillColor().r,
            bossHealthBarFill.getFillColor().g,
            bossHealthBarFill.getFillColor().b,
            static_cast<sf::Uint8>(pulseAlpha)
        ));
    }

    if (bossHealth < bossMaxHealth * 0.1f) {
        
        sf::RectangleShape warningOverlay(sf::Vector2f(window.getSize().x, window.getSize().y));
        warningOverlay.setFillColor(sf::Color(255, 0, 0, 30));
        window.draw(warningOverlay);
    }
}
