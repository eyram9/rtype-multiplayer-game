#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <iostream>
#include <cmath>

namespace ecs {
    
    struct Sprite {
        
        std::vector<sf::Texture> frames;
        sf::Sprite sprite;
        
        int currentFrame {0};
        float frameTimer {0.0f};
        float frameDuration {0.1f};  
        int frameCount {0};
        bool loop {true};
        bool active {true};
        bool animationFinished {false};
        
        bool centerOrigin {true};
        sf::Color color {sf::Color::White};

        float scaleX {1.0f};
        float scaleY {1.0f};
        float rotation {0.0f};
        bool visible {true};

        bool hasShineEffect {false};
        bool hasChargeEffect {false};
        float effectTimer {0.0f};
        
        bool loadFromFiles(const std::string& basePath, const std::string& extension, int maxFrames) {
            frames.clear();
            frameCount = 0;
            
            for (int i = 0; i < maxFrames; ++i) {
                std::string filename = basePath + std::to_string(i) + extension;
                sf::Texture texture;
                
                if (texture.loadFromFile(filename)) {
                    frames.push_back(std::move(texture));
                    frameCount++;
                } else {
                    
                    break;
                }
            }
            
            if (frameCount > 0) {
                sprite.setTexture(frames[0]);
                
                for (auto& frame : frames) {
                    frame.setSmooth(false);
                }
                if (centerOrigin) {
                    sf::FloatRect bounds = sprite.getLocalBounds();
                    sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
                }
                sprite.setColor(color);
                return true;
            }
            
            std::cerr << "Failed to load any frames from: " << basePath << std::endl;
            return false;
        }
        
        bool loadSingleFrame(const std::string& path) {
            frames.clear();
            frames.resize(1);
            
            if (frames[0].loadFromFile(path)) {
                frameCount = 1;
                frames[0].setSmooth(false); 
                sprite.setTexture(frames[0]);
                if (centerOrigin) {
                    sf::FloatRect bounds = sprite.getLocalBounds();
                    sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
                }
                sprite.setColor(color);
                return true;
            }
            
            std::cerr << "Failed to load sprite: " << path << std::endl;
            return false;
        }
        
        void updateAnimation(float deltaTime) {
            if (!active || frameCount <= 1) return;
            
            frameTimer += deltaTime;
            
            if (frameTimer >= frameDuration) {
                frameTimer = 0.0f;
                currentFrame++;
                
                if (currentFrame >= frameCount) {
                    if (loop) {
                        currentFrame = 0;
                    } else {
                        currentFrame = frameCount - 1;
                        animationFinished = true;
                        active = false;
                    }
                }
                
                if (currentFrame < frameCount && currentFrame >= 0) {
                    sprite.setTexture(frames[currentFrame]);
                }
            }

            updateEffects(deltaTime);
        }
        
        void resetAnimation() {
            currentFrame = 0;
            frameTimer = 0.0f;
            animationFinished = false;
            active = true;
            
            if (frameCount > 0) {
                sprite.setTexture(frames[0]);
            }
        }
        
        void setAnimationParams(float duration, bool shouldLoop) {
            frameDuration = duration;
            loop = shouldLoop;
        }
        
        void setPosition(float x, float y) {
            sprite.setPosition(x, y);
        }
        
        void setColor(const sf::Color& newColor) {
            color = newColor;
            sprite.setColor(color);
        }
        
        void setScale(float newScaleX, float newScaleY) {
            scaleX = newScaleX;
            scaleY = newScaleY;
            sprite.setScale(scaleX, scaleY);
        }
        
        void setRotation(float angle) {
            rotation = angle;
            sprite.setRotation(rotation);
        }
        
        void setVisible(bool isVisible) {
            visible = isVisible;
        }
        
        void enableShineEffect() {
            hasShineEffect = true;
            effectTimer = 0.0f;
        }
        
        void enableChargeEffect() {
            hasChargeEffect = true;
            effectTimer = 0.0f;
        }
        
        void updateEffects(float deltaTime) {
            if (hasShineEffect) {
                effectTimer += deltaTime;
                
                float alpha = 128.0f + 127.0f * std::sin(effectTimer * 10.0f);
                sf::Color shineColor = color;
                shineColor.a = static_cast<sf::Uint8>(alpha);
                sprite.setColor(shineColor);
            }
            
            if (hasChargeEffect) {
                effectTimer += deltaTime;
                
                float pulseFactor = 1.0f + 0.3f * std::sin(effectTimer * 8.0f);
                sprite.setScale(scaleX * pulseFactor, scaleY * pulseFactor);
            }
        }
        
        sf::Vector2f getDimensions() const {
            if (frameCount > 0) {
                sf::FloatRect bounds = sprite.getLocalBounds();
                return sf::Vector2f(bounds.width, bounds.height);
            }
            return sf::Vector2f(0.0f, 0.0f);
        }
        
        sf::FloatRect getGlobalBounds() const {
            return sprite.getGlobalBounds();
        }
        
        bool isAnimationFinished() const {
            return animationFinished;
        }
    };
}