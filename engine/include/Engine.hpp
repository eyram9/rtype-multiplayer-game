#pragma once
#include <vector>
#include <memory>
#include "ecs/core/Registry.hpp"
#include "ecs/utils/EntityFactory.hpp"
#include "ecs/components/Enemy.hpp"
#include "ecs/components/Bullet.hpp"

class AudioManager;
namespace sf {
    class RenderWindow;
    class Font;
}

class Engine {
public:
    Engine();
    void run();
    void stop();
    void update(float deltaTime);
    bool isRunning() const { return _isRunning; }
    float getLastFrameTime() const { return _lastFrameTime; }
    
    ecs::Registry& getECSRegistry() { return _ecsRegistry; }
    const ecs::Registry& getECSRegistry() const { return _ecsRegistry; }
    
    ecs::EntityId createPlayerEntity(int playerId, float x, float y, float speed, 
                                    float windowWidth, float windowHeight, 
                                    AudioManager* audioManager = nullptr);
    ecs::EntityId createEnemyEntity(int enemyId, float x, float y, ecs::EnemyType type, 
                                   ecs::SpawnSide spawnSide, float speed);
    ecs::EntityId createBulletEntity(float x, float y, float vx, float vy, 
                                    ecs::BulletType type, int ownerId = -1, 
                                    bool isPlayerBullet = true, AudioManager* audioManager = nullptr);
    ecs::EntityId createExplosionEntity(float x, float y, AudioManager* audioManager = nullptr);
    
    template<typename T, typename... Args>
    T& addECSSystem(Args&&... args) {
        return _ecsRegistry.addSystem<T>(std::forward<Args>(args)...);
    }
    
    template<typename T>
    T* getECSSystem() {
        return _ecsRegistry.getSystem<T>();
    }
    
    void updateECSSystems(float deltaTime);
    void initializeECSSystems();
    
    void setupECSRenderIntegration(sf::RenderWindow* window, sf::Font* font = nullptr);
    void configureECSAudioIntegration(AudioManager* audioManager);
    bool isECSInitialized() const { return _ecsInitialized; }

private:
    bool _isRunning;
    float _lastFrameTime;
    
    ecs::Registry _ecsRegistry;
    bool _ecsInitialized;
};