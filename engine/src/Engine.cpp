#include "Engine.hpp"
#include <chrono>
#include <thread>
#include <iostream>

Engine::Engine() : _isRunning(false), _lastFrameTime(0.0f), _ecsInitialized(false) {}

void Engine::run() {
    _isRunning = true;
    auto lastTime = std::chrono::high_resolution_clock::now();
    
    while (_isRunning) {
        auto currentTime = std::chrono::high_resolution_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;
        _lastFrameTime = deltaTime;

        update(deltaTime);
        
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}

void Engine::update(float deltaTime) {
    if (_ecsInitialized) {
        updateECSSystems(deltaTime);
        _ecsRegistry.flushDestructions();
    }
}

void Engine::stop() {
    _isRunning = false;
}

void Engine::updateECSSystems(float deltaTime) {
    _ecsRegistry.updateSystems(deltaTime);
}

void Engine::initializeECSSystems() {
    
    _ecsInitialized = true;
}

void Engine::setupECSRenderIntegration(sf::RenderWindow* window, sf::Font* font) {

}

void Engine::configureECSAudioIntegration(AudioManager* audioManager) {

}

ecs::EntityId Engine::createPlayerEntity(int playerId, float x, float y, float speed, 
                                        float windowWidth, float windowHeight, 
                                        AudioManager* audioManager) {
    auto entityId = _ecsRegistry.createEntity();

    _ecsRegistry.addComponent<ecs::Transform>(entityId, {x, y, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f});
    _ecsRegistry.addComponent<ecs::Velocity>(entityId, {0.0f, 0.0f, speed});
    _ecsRegistry.addComponent<ecs::Health>(entityId, {1000, 1000, true, false});
    _ecsRegistry.addComponent<ecs::Player>(entityId, {playerId, windowWidth, windowHeight});
    
    return entityId;
}

ecs::EntityId Engine::createEnemyEntity(int enemyId, float x, float y, ecs::EnemyType type, 
                                       ecs::SpawnSide spawnSide, float speed) {
    auto entityId = _ecsRegistry.createEntity();

    _ecsRegistry.addComponent<ecs::Transform>(entityId, {x, y, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f});
    _ecsRegistry.addComponent<ecs::Velocity>(entityId, {-speed, 0.0f, speed});
    _ecsRegistry.addComponent<ecs::Health>(entityId, {50, 50, true, false});
    _ecsRegistry.addComponent<ecs::Enemy>(entityId, {enemyId, type, spawnSide, 0.0f});
    
    return entityId;
}

ecs::EntityId Engine::createBulletEntity(float x, float y, float vx, float vy, 
                                        ecs::BulletType type, int ownerId, 
                                        bool isPlayerBullet, AudioManager* audioManager) {
    auto entityId = _ecsRegistry.createEntity();

    _ecsRegistry.addComponent<ecs::Transform>(entityId, {x, y, 0.0f, 1.0f, 1.0f, 8.0f, 8.0f});
    _ecsRegistry.addComponent<ecs::Velocity>(entityId, {vx, vy, std::sqrt(vx*vx + vy*vy)});
    ecs::Bullet bullet(type, std::sqrt(vx*vx + vy*vy), 3.0f, 1);
    bullet.setOwner(ownerId, isPlayerBullet);
    _ecsRegistry.addComponent<ecs::Bullet>(entityId, bullet);
    
    return entityId;
}

ecs::EntityId Engine::createExplosionEntity(float x, float y, AudioManager* audioManager) {
    auto entityId = _ecsRegistry.createEntity();

    _ecsRegistry.addComponent<ecs::Transform>(entityId, {x, y, 0.0f, 1.0f, 1.0f, 64.0f, 64.0f});
    ecs::Explosion explosion(0.1f, 6);
    _ecsRegistry.addComponent<ecs::Explosion>(entityId, explosion);
    
    return entityId;
}