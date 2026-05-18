#pragma once

#include <thread>
#include <atomic>
#include <unordered_map>
#include <vector>
#include <memory>
#include <string>

#include <netinet/in.h>
#include "../../engine/include/Network.hpp"
#include "../../engine/include/ecs/core/Registry.hpp"
#include "../../engine/include/ecs/components/Transform.hpp"
#include "../../engine/include/ecs/components/Velocity.hpp"
#include "../../engine/include/ecs/components/Health.hpp"
#include "../../engine/include/ecs/components/Enemy.hpp"
#include "../../engine/include/ecs/components/Bullet.hpp"
#include "../../engine/include/ecs/components/Player.hpp"
#include "../../engine/include/ecs/systems/MovementSystem.hpp"
#include "../../engine/include/ecs/systems/CollisionSystem.hpp"

struct PlayerState {
    float x = 0.0f;
    float y = 0.0f;
    float dirX = 0.0f;
    float dirY = 0.0f;
};

struct Room {
    uint32_t id;
    std::string name;
    std::vector<uint32_t> players; 
    static constexpr uint32_t MAX_PLAYERS = 4;
    
    Room() : id(0), name("") {}
    
    Room(uint32_t roomId, const std::string& roomName) 
        : id(roomId), name(roomName) {}
    
    bool isFull() const {
        return players.size() >= MAX_PLAYERS;
    }
    
    bool addPlayer(uint32_t playerId) {
        if (isFull()) return false;
        for (uint32_t pid : players) {
            if (pid == playerId) return false; 
        }
        players.push_back(playerId);
        return true;
    }
    
    void removePlayer(uint32_t playerId) {
        players.erase(
            std::remove(players.begin(), players.end(), playerId),
            players.end()
        );
    }
};

class GameServer {
public:
    GameServer(uint16_t port);
    ~GameServer();

    void start();
    void stop();

private:
    void serverLoop();
    void handleMessage(const std::vector<uint8_t>& data, size_t len, const sockaddr_in& clientAddr);
    void broadcast(const std::vector<uint8_t>& data);
    void broadcast(const std::vector<uint8_t>& payload, uint32_t messageType);

    void updateEntities(float deltaTime);
    void sendGameStateUpdate();

    void spawnInitialEnemies(int count = 4, uint32_t roomId = 0);

    ecs::EntityId createEnemyEntity(float x, float y, ecs::EnemyType type, 
                                    ecs::SpawnSide spawnSide, float speed, int health = 2);

    ecs::EntityId createBulletEntity(float x, float y, float vx, float vy, 
                                     ecs::BulletType type, uint32_t ownerId, bool isPlayerBullet);

    int _sockfd;
    std::thread _thread;
    std::atomic<bool> _running;

    std::unordered_map<uint32_t, sockaddr_in> _clients;
    std::unordered_map<uint32_t, PlayerState> _playerStates;
    std::unordered_map<std::string, uint32_t> _addrToPlayerId; 
    
    std::unordered_map<ecs::EntityId, uint32_t> _projectileOwner;

    std::unordered_map<uint32_t, Room> _rooms; 
    std::unordered_map<uint32_t, uint32_t> _playerRoom; 
    std::unordered_map<uint32_t, std::vector<uint32_t>> _entityRoom; 

    void broadcastToRoom(uint32_t roomId, const std::vector<uint8_t>& data);
    void broadcastToRoom(uint32_t roomId, const std::vector<uint8_t>& payload, uint32_t messageType);
    std::vector<uint32_t> clientsInRoom(uint32_t roomId) const;

    ecs::Registry _registry;

    std::unique_ptr<ecs::MovementSystem> _movementSystem;
    std::unique_ptr<ecs::CollisionSystem> _collisionSystem;
    
    static uint32_t nextPlayerId;
    static uint32_t nextRoomId;
};
