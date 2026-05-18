#pragma once

#include "../components/Sprite.hpp"
#include "../components/Enemy.hpp"
#include "../components/Bullet.hpp"
#include <string>
#include <vector>
#include <iostream>

namespace ecs {

class SpriteLoader {
public:
    
    static bool loadPlayerSprites(Sprite& sprite) {
        const std::string basePath = "assets/textures/shipSprite/ship";
        const std::string extension = ".gif";
        const int maxFrames = 4; 
        
        if (!sprite.loadFromFiles(basePath, extension, maxFrames)) {
            logLoadingError(basePath + "*" + extension, "Player sprites");
            return false;
        }
        
        sprite.setAnimationParams(0.1f, true); 
        sprite.centerOrigin = true;
        
        return true;
    }
    
    static bool loadEnemySprites(Sprite& sprite, EnemyType type) {
        std::string basePath;
        std::string extension = ".gif";
        int maxFrames = 1;
        
        switch (type) {
            case EnemyType::BASIC:
                basePath = "assets/textures/basic/enemy";
                maxFrames = 5; 
                break;
                
            case EnemyType::BIG_ENEMY:
                basePath = "assets/textures/big-Enemy/big";
                maxFrames = 4; 
                break;
                
            case EnemyType::ZIGZAG:
            case EnemyType::WAVE:
                
                basePath = "assets/textures/basic/enemy";
                maxFrames = 5;
                break;
                
            default:
                logLoadingError("Unknown enemy type", "Enemy sprites");
                return false;
        }
        
        if (!sprite.loadFromFiles(basePath, extension, maxFrames)) {
            logLoadingError(basePath + "*" + extension, "Enemy sprites");
            return false;
        }
        
        sprite.setAnimationParams(0.15f, true); 
        sprite.centerOrigin = true;
        
        return true;
    }
    
    static bool loadBulletSprites(Sprite& sprite, BulletType type) {
        std::string spritePath;
        
        switch (type) {
            case BulletType::NORMAL:
                spritePath = "assets/textures/blue_bullet/blue0.gif";
                break;
                
            case BulletType::SPECIAL:
                spritePath = "assets/textures/blue_bullet/blue0.gif"; 
                break;
                
            case BulletType::ENEMY_BULLET:
                spritePath = "assets/textures/enemy-bullet/bullet.gif";
                break;
                
            default:
                logLoadingError("Unknown bullet type", "Bullet sprites");
                return false;
        }
        
        if (!sprite.loadSingleFrame(spritePath)) {
            logLoadingError(spritePath, "Bullet sprite");
            return false;
        }
        
        sprite.centerOrigin = true;
        sprite.setAnimationParams(0.1f, false); 
        
        switch (type) {
            case BulletType::NORMAL:
                sprite.setColor(sf::Color::Cyan);
                break;
            case BulletType::SPECIAL:
                sprite.setColor(sf::Color::Yellow);
                break;
            case BulletType::ENEMY_BULLET:
                sprite.setColor(sf::Color::Red);
                break;
        }
        
        return true;
    }
    
    static bool loadExplosionSprites(Sprite& sprite) {
        const std::string basePath = "assets/textures/explosion/expo";
        const std::string extension = ".gif";
        const int maxFrames = 6; 
        
        if (!sprite.loadFromFiles(basePath, extension, maxFrames)) {
            logLoadingError(basePath + "*" + extension, "Explosion sprites");
            return false;
        }
        
        sprite.setAnimationParams(0.1f, false); 
        sprite.centerOrigin = true;
        
        return true;
    }
    
    static bool loadShineSprites(Sprite& sprite) {
        const std::string basePath = "assets/textures/shi/shine";
        const std::string extension = ".gif";
        const int maxFrames = 2; 
        
        if (!sprite.loadFromFiles(basePath, extension, maxFrames)) {
            logLoadingError(basePath + "*" + extension, "Shine effect sprites");
            return false;
        }
        
        sprite.setAnimationParams(0.1f, true); 
        sprite.centerOrigin = true;
        
        return true;
    }
    
    static bool loadSpecialEnemySprites(Sprite& sprite, const std::string& specialType) {
        std::string basePath;
        std::string extension = ".gif";
        int maxFrames = 1;
        
        if (specialType == "shooter") {
            basePath = "assets/textures/special/shooter";
            maxFrames = 3; 
        } else if (specialType == "armored") {
            basePath = "assets/textures/big-Enemy/big";
            maxFrames = 4; 
        } else if (specialType == "boss") {
            std::string fullPath = "assets/textures/big-Enemy/grand.gif";
            
            if (!sprite.loadSingleFrame(fullPath)) {
                logLoadingError(fullPath, "Boss sprite");
                return false;
            }
            
            sprite.centerOrigin = true;
            sprite.setAnimationParams(0.1f, false);
            return true;
        } else {
            logLoadingError("Unknown special enemy type: " + specialType, "Special enemy sprites");
            return false;
        }
        
        if (!sprite.loadFromFiles(basePath, extension, maxFrames)) {
            logLoadingError(basePath + "*" + extension, "Special enemy sprites");
            return false;
        }
        
        sprite.setAnimationParams(0.12f, true); 
        sprite.centerOrigin = true;
        
        return true;
    }
    
    static bool validateSpriteFiles(const std::vector<std::string>& paths) {
        for (const std::string& path : paths) {
            sf::Texture testTexture;
            if (!testTexture.loadFromFile(path)) {
                logLoadingError(path, "File validation");
                return false;
            }
        }
        return true;
    }
    
    static std::vector<std::string> generateSpritePaths(const std::string& basePath, 
                                                       const std::string& extension, 
                                                       int maxFrames) {
        std::vector<std::string> paths;
        paths.reserve(maxFrames);
        
        for (int i = 0; i < maxFrames; ++i) {
            paths.push_back(basePath + std::to_string(i) + extension);
        }
        
        return paths;
    }
    
    static bool loadBackgroundSprite(Sprite& sprite, const std::string& backgroundType = "back1") {
        std::string spritePath;
        
        if (backgroundType == "back1") {
            spritePath = "assets/textures/back1.jpg";
        } else if (backgroundType == "back2") {
            spritePath = "assets/textures/back2.jpeg";
        } else {
            logLoadingError("Unknown background type: " + backgroundType, "Background sprite");
            return false;
        }
        
        if (!sprite.loadSingleFrame(spritePath)) {
            logLoadingError(spritePath, "Background sprite");
            return false;
        }
        
        sprite.centerOrigin = false; 
        sprite.setAnimationParams(0.1f, false); 
        
        return true;
    }

private:
    
    static void logLoadingError(const std::string& path, const std::string& context) {
        std::cerr << "[SpriteLoader] Error loading " << context << ": " << path << std::endl;
    }
};

} 