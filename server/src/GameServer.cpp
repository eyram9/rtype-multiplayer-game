#include "GameServer.hpp"
#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <chrono>
#include <arpa/inet.h>
#include <algorithm>

uint32_t GameServer::nextPlayerId = 1;
uint32_t GameServer::nextRoomId = 1;

std::string addrToString(const sockaddr_in& addr) {
    return std::string(inet_ntoa(addr.sin_addr)) + ":" + std::to_string(ntohs(addr.sin_port));
}

GameServer::GameServer(uint16_t port) : _running(false) {
    _sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (_sockfd < 0) {
        std::perror("[Server] socket");
        return;
    }
    
    sockaddr_in servaddr{};
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(port);
    if (bind(_sockfd, (const sockaddr*)&servaddr, sizeof(servaddr)) == 0) {
        std::cout << "[Server] Bound UDP socket on port " << port << std::endl;
    } else {
        std::perror("[Server] bind");
    }

    _movementSystem = std::make_unique<ecs::MovementSystem>();
    _movementSystem->initialize(_registry);
    _collisionSystem = std::make_unique<ecs::CollisionSystem>();
    _collisionSystem->initialize(_registry);

}

GameServer::~GameServer() {
    stop();
    if (_sockfd >= 0) {
        close(_sockfd);
    }
}

void GameServer::start() {
    _running = true;
    _thread = std::thread(&GameServer::serverLoop, this);
}

void GameServer::stop() {
    _running = false;
    if (_thread.joinable()) {
        _thread.join();
    }
}

ecs::EntityId GameServer::createEnemyEntity(float x, float y, ecs::EnemyType type, 
                                             ecs::SpawnSide spawnSide, float speed, int health) {
    ecs::EntityId enemyId = _registry.createEntity();

    ecs::Transform transform{x, y, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f};
    _registry.addComponent<ecs::Transform>(enemyId, transform);

    ecs::Velocity velocity{0.0f, 0.0f, speed};
    switch (spawnSide) {
        case ecs::SpawnSide::RIGHT:
            velocity.vx = -speed;
            break;
        case ecs::SpawnSide::TOP:
            velocity.vy = speed;
            break;
        case ecs::SpawnSide::BOTTOM:
            velocity.vy = -speed;
            break;
    }
    _registry.addComponent<ecs::Velocity>(enemyId, velocity);

    ecs::Health enemyHealth{health, health, true, false};
    enemyHealth.invulnerabilityDuration = 0.0f; 
    _registry.addComponent<ecs::Health>(enemyId, enemyHealth);

    ecs::Enemy enemy{static_cast<int>(enemyId), type, spawnSide, speed};
    _registry.addComponent<ecs::Enemy>(enemyId, enemy);
    
    return enemyId;
}

ecs::EntityId GameServer::createBulletEntity(float x, float y, float vx, float vy, 
                                              ecs::BulletType type, uint32_t ownerId, bool isPlayerBullet) {
    ecs::EntityId bulletId = _registry.createEntity();

    ecs::Transform transform{x, y, 0.0f, 1.0f, 1.0f, 16.0f, 16.0f};
    _registry.addComponent<ecs::Transform>(bulletId, transform);

    ecs::Velocity velocity{vx, vy, std::sqrt(vx*vx + vy*vy)};
    _registry.addComponent<ecs::Velocity>(bulletId, velocity);

    ecs::Bullet bullet(type, velocity.getSpeed(), 3.0f, type == ecs::BulletType::SPECIAL ? 2 : 1);
    bullet.setOwner(ownerId, isPlayerBullet);
    _registry.addComponent<ecs::Bullet>(bulletId, bullet);
    
    return bulletId;
}

void GameServer::spawnInitialEnemies(int count, uint32_t roomId) {
    for (int i = 0; i < count; ++i) {
        
        float x = 900.0f + static_cast<float>(i * 60);
        float y = 120.0f + static_cast<float>((i * 43) % 400);
        
        ecs::EntityId enemyId = createEnemyEntity(x, y, ecs::EnemyType::BASIC, 
                                                   ecs::SpawnSide::RIGHT, 120.0f, 2);

        std::vector<uint8_t> pl(sizeof(uint32_t) + sizeof(uint8_t) + sizeof(float)*2);
        size_t off = 0;
        uint32_t ueid = enemyId;
        memcpy(pl.data() + off, &ueid, sizeof(uint32_t)); off += sizeof(uint32_t);
        uint8_t etype = 2; 
        memcpy(pl.data() + off, &etype, sizeof(uint8_t)); off += sizeof(uint8_t);
        memcpy(pl.data() + off, &x, sizeof(float)); off += sizeof(float);
        memcpy(pl.data() + off, &y, sizeof(float)); off += sizeof(float);

        if (roomId > 0) {
            broadcastToRoom(roomId, pl, MSG_ENTITY_SPAWN);
            _entityRoom[enemyId].push_back(roomId);
        } else {
            broadcast(pl, MSG_ENTITY_SPAWN);
        }
        
        std::cout << "[Server] Spawned enemy " << enemyId << " at (" << x << "," << y << ")" 
                  << (roomId > 0 ? " for room " + std::to_string(roomId) : "") << std::endl;
    }
}

void GameServer::sendGameStateUpdate() {
    
    struct EntitySnapshot { uint32_t id; uint8_t type; float x; float y; };
    std::vector<EntitySnapshot> snapshots;

    for (auto &p : _playerStates) {
        EntitySnapshot s{};
        s.id = p.first;
        s.type = 1; 
        s.x = p.second.x;
        s.y = p.second.y;
        snapshots.push_back(s);
    }

    _registry.forEach<ecs::Transform, ecs::Enemy>([&](ecs::EntityId id, auto components) {
        auto [transform, enemy] = components;
        if (transform && enemy) {
            EntitySnapshot s{};
            s.id = id;
            s.type = 2; 
            s.x = transform->x;
            s.y = transform->y;
            snapshots.push_back(s);
        }
    });

    _registry.forEach<ecs::Transform, ecs::Bullet>([&](ecs::EntityId id, auto components) {
        auto [transform, bullet] = components;
        if (transform && bullet) {
            EntitySnapshot s{};
            s.id = id;
            s.type = 3; 
            s.x = transform->x;
            s.y = transform->y;
            snapshots.push_back(s);
        }
    });

    uint32_t tick = static_cast<uint32_t>(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());

    uint16_t entityCount = static_cast<uint16_t>(snapshots.size());
    size_t payloadSize = sizeof(uint32_t) + sizeof(uint16_t) + entityCount * (sizeof(uint32_t) + sizeof(uint8_t) + sizeof(float) * 2);
    std::vector<uint8_t> packet(sizeof(MessageHeader) + payloadSize);
    MessageHeader header(MSG_GAME_STATE_UPDATE, static_cast<uint32_t>(payloadSize), 0);
    memcpy(packet.data(), &header, sizeof(MessageHeader));
    size_t offset = sizeof(MessageHeader);
    memcpy(packet.data() + offset, &tick, sizeof(uint32_t));
    offset += sizeof(uint32_t);
    memcpy(packet.data() + offset, &entityCount, sizeof(uint16_t));
    offset += sizeof(uint16_t);
    for (auto &e : snapshots) {
        memcpy(packet.data() + offset, &e.id, sizeof(uint32_t));
        offset += sizeof(uint32_t);
        memcpy(packet.data() + offset, &e.type, sizeof(uint8_t));
        offset += sizeof(uint8_t);
        memcpy(packet.data() + offset, &e.x, sizeof(float));
        offset += sizeof(float);
        memcpy(packet.data() + offset, &e.y, sizeof(float));
        offset += sizeof(float);
    }

    std::unordered_map<uint32_t, std::vector<uint32_t>> roomsToPlayers;
    for (const auto& pair : _playerRoom) {
        roomsToPlayers[pair.second].push_back(pair.first);
    }

    for (const auto& roomPair : roomsToPlayers) {
        broadcastToRoom(roomPair.first, packet);
    }
}

void GameServer::serverLoop() {
    using clock = std::chrono::steady_clock;
    auto lastUpdate = clock::now();
    float accumulator = 0.0f;
    const float tickRate = 1.0f / 60.0f;
    static float sendTimer = 0.0f;

    std::cout << "[Server] Entering main loop" << std::endl;

    while (_running) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(_sockfd, &readfds);
        timeval tv{0, 1000};
        int activity = select(_sockfd + 1, &readfds, nullptr, nullptr, &tv);

        if (activity > 0 && FD_ISSET(_sockfd, &readfds)) {
            uint8_t buffer[1024];
            sockaddr_in cliaddr{};
            socklen_t len = sizeof(cliaddr);
            ssize_t n = recvfrom(_sockfd, buffer, sizeof(buffer), 0, (sockaddr*)&cliaddr, &len);
            if (n > 0) {
                char addrbuf[INET_ADDRSTRLEN] = {0};
                inet_ntop(AF_INET, &cliaddr.sin_addr, addrbuf, sizeof(addrbuf));
                std::vector<uint8_t> data(buffer, buffer + n);
                handleMessage(data, n, cliaddr);
            }
        }

        auto now = clock::now();
        float delta = std::chrono::duration<float>(now - lastUpdate).count();
        lastUpdate = now;
        accumulator += delta;
        while (accumulator >= tickRate) {
            updateEntities(tickRate);
            _registry.flushDestructions();
            accumulator -= tickRate;
        }
        sendTimer += delta;
        if (sendTimer >= (1.0f / 20.0f)) {
            sendGameStateUpdate();
            sendTimer = 0.0f;
            static int heartbeat = 0;
            if ((++heartbeat % 20) == 0) {
                std::cout << "[Server] heartbeat - clients connected: " << _clients.size() << std::endl;
            }
        }
    }
}

void GameServer::handleMessage(const std::vector<uint8_t>& data, size_t len, const sockaddr_in& clientAddr) {
    if (len < sizeof(MessageHeader)) return;
    MessageHeader header;
    std::memcpy(&header, data.data(), sizeof(MessageHeader));

    std::string addrStr = addrToString(clientAddr);

    auto sendReplyBinary = [&](const sockaddr_in &addr, uint32_t type, const std::vector<uint8_t> &payload) {
        MessageHeader h(type, static_cast<uint32_t>(payload.size()), 0);
        std::vector<uint8_t> buffer(sizeof(MessageHeader) + payload.size());
        memcpy(buffer.data(), &h, sizeof(MessageHeader));
        if (!payload.empty()) memcpy(buffer.data() + sizeof(MessageHeader), payload.data(), payload.size());
        sendto(_sockfd, buffer.data(), buffer.size(), 0, (const sockaddr*)&addr, sizeof(addr));
    };

    if (header.type == MSG_CONNECT || (header.type == MSG_CONNECT && len >= sizeof(MessageHeader))) {
        
        std::string msg;
        if (header.length > 0 && len >= sizeof(MessageHeader) + header.length) {
            msg = std::string(reinterpret_cast<const char*>(data.data() + sizeof(MessageHeader)), header.length);
        }
        
        if (header.type == MSG_CONNECT || msg == "connect") {
            uint32_t playerId;
            if (_addrToPlayerId.count(addrStr)) {
                playerId = _addrToPlayerId[addrStr];
                std::cout << "[Server] Client reconnected: #" << playerId << " (" << addrStr << ")" << std::endl;
            } else {
                playerId = nextPlayerId++;
                _addrToPlayerId[addrStr] = playerId;
                _clients[playerId] = clientAddr;
                std::cout << "[Server] NEW CLIENT CONNECTED: #" << playerId << " from " << addrStr << std::endl;
            }

            uint32_t pid = playerId;
            std::vector<uint8_t> payload(sizeof(uint32_t));
            memcpy(payload.data(), &pid, sizeof(uint32_t));
            sendReplyBinary(clientAddr, MSG_CONNECT_ACK, payload);

            PlayerState ps;
            ps.x = 100.0f;
            ps.y = 300.0f;
            ps.dirX = 0.0f;
            ps.dirY = 0.0f;
            _playerStates[playerId] = ps;
            std::cout << "[Server] Player #" << playerId << " initialized at position (" << ps.x << "," << ps.y << ")" << std::endl;

            return;
        }
    }

    uint32_t playerId = 0;
    if (_addrToPlayerId.count(addrStr)) {
        playerId = _addrToPlayerId[addrStr];
    }

    if (header.type == MSG_CREATE_ROOM) {
        std::string roomName = "Room " + std::to_string(nextRoomId);
        if (header.length > 0 && len >= sizeof(MessageHeader) + header.length) {
            roomName = std::string(reinterpret_cast<const char*>(data.data() + sizeof(MessageHeader)), header.length);
        }
        
        uint32_t roomId = nextRoomId++;
        _rooms[roomId] = Room(roomId, roomName);

        if (playerId > 0 && _rooms[roomId].addPlayer(playerId)) {
            _playerRoom[playerId] = roomId;
            std::cout << "[Server] Room #" << roomId << " created: '" << roomName 
                      << "' by Player #" << playerId << std::endl;

            std::vector<uint8_t> payload(sizeof(uint32_t) + sizeof(uint16_t) + roomName.size());
            size_t off = 0;
            memcpy(payload.data() + off, &roomId, sizeof(uint32_t)); off += sizeof(uint32_t);
            uint16_t nameLen = static_cast<uint16_t>(roomName.size());
            memcpy(payload.data() + off, &nameLen, sizeof(uint16_t)); off += sizeof(uint16_t);
            memcpy(payload.data() + off, roomName.data(), roomName.size());
            sendReplyBinary(clientAddr, MSG_ROOM_CREATED, payload);

            spawnInitialEnemies(4, roomId);
        } else {
            std::cout << "[Server] Failed to create room for Player #" << playerId << std::endl;
        }
        return;
    }

    if (header.type == MSG_JOIN_ROOM) {
        if (len >= sizeof(MessageHeader) + sizeof(uint32_t)) {
            uint32_t roomId;
            memcpy(&roomId, data.data() + sizeof(MessageHeader), sizeof(uint32_t));
            
        if (_rooms.count(roomId)) {
            Room& room = _rooms[roomId];
            if (playerId > 0 && room.addPlayer(playerId)) {
                _playerRoom[playerId] = roomId;
                std::cout << "[Server] Player #" << playerId << " joined Room #" << roomId 
                          << " '" << room.name << "'" << std::endl;

                std::vector<uint8_t> payload(sizeof(uint32_t) + sizeof(uint16_t) + room.name.size());
                size_t off = 0;
                memcpy(payload.data() + off, &roomId, sizeof(uint32_t)); off += sizeof(uint32_t);
                uint16_t nameLen = static_cast<uint16_t>(room.name.size());
                memcpy(payload.data() + off, &nameLen, sizeof(uint16_t)); off += sizeof(uint16_t);
                memcpy(payload.data() + off, room.name.data(), room.name.size());
                sendReplyBinary(clientAddr, MSG_ROOM_JOINED, payload);

                if (room.players.size() == 1) {
                    spawnInitialEnemies(4, roomId);
                }
            } else {
                    std::cout << "[Server] Failed to join Room #" << roomId 
                              << " (full or already in room)" << std::endl;
                    
                    std::vector<uint8_t> payload(1);
                    payload[0] = 1; 
                    sendReplyBinary(clientAddr, MSG_ACK, payload);
                }
            } else {
                std::cout << "[Server] Room #" << roomId << " not found" << std::endl;
                std::vector<uint8_t> payload(1);
                payload[0] = 2; 
                sendReplyBinary(clientAddr, MSG_ACK, payload);
            }
        }
        return;
    }

    if (header.type == MSG_LIST_ROOMS) {
        std::vector<uint8_t> payload;
        uint16_t roomCount = static_cast<uint16_t>(_rooms.size());
        payload.resize(sizeof(uint16_t));
        memcpy(payload.data(), &roomCount, sizeof(uint16_t));
        
        for (const auto& pair : _rooms) {
            const Room& room = pair.second;
            uint32_t rid = room.id;
            uint16_t nameLen = static_cast<uint16_t>(room.name.size());
            uint8_t playerCount = static_cast<uint8_t>(room.players.size());
            
            size_t oldSize = payload.size();
            payload.resize(oldSize + sizeof(uint32_t) + sizeof(uint16_t) + sizeof(uint8_t) + nameLen);
            size_t off = oldSize;
            memcpy(payload.data() + off, &rid, sizeof(uint32_t)); off += sizeof(uint32_t);
            memcpy(payload.data() + off, &nameLen, sizeof(uint16_t)); off += sizeof(uint16_t);
            memcpy(payload.data() + off, room.name.data(), nameLen); off += nameLen;
            memcpy(payload.data() + off, &playerCount, sizeof(uint8_t));
        }
        
        sendReplyBinary(clientAddr, MSG_ROOM_LIST, payload);
        return;
    }

    if (playerId == 0 || _playerRoom.count(playerId) == 0) {
        
        return;
    }
    
    uint32_t playerRoomId = _playerRoom[playerId];

    if (header.type == MSG_PLAYER_MOVEMENT && header.length >= 8) {
        PlayerMovement move = PlayerMovement::deserialize(data.data() + sizeof(MessageHeader));
        float oldX = _playerStates[playerId].x;
        float oldY = _playerStates[playerId].y;
        _playerStates[playerId].x = move.dirX;
        _playerStates[playerId].y = move.dirY;
        _playerStates[playerId].dirX = 0.0f;
        _playerStates[playerId].dirY = 0.0f;
        
        std::cout << "[Server] Player #" << playerId << " MOVEMENT: (" 
                  << oldX << "," << oldY << ") -> (" << move.dirX << "," << move.dirY << ")" << std::endl;
        
        std::vector<uint8_t> payload(sizeof(uint8_t) * 2);
        payload[0] = 'o';
        payload[1] = 'k';
        sendReplyBinary(clientAddr, MSG_ACK, payload);
        return;
    }

    if (header.type == MSG_PLAYER_ACTION && header.length >= 1) {
        if (playerId == 0) {
            std::cout << "[Server] Action received from unknown client " << addrStr << std::endl;
            return;
        }
        
        PlayerAction action = PlayerAction::deserialize(data.data() + sizeof(MessageHeader));
        
        std::string actionName;
        switch (action.action) {
            case 0: actionName = "SHOOT (normal bullet)"; break;
            case 1: actionName = "SPECIAL SHOOT (super-charged)"; break;
            default: actionName = "UNKNOWN ACTION (" + std::to_string(action.action) + ")"; break;
        }
        
        std::cout << "[Server] Player #" << playerId << " ACTION: " << actionName << std::endl;
        
        std::vector<uint8_t> payload(sizeof(uint8_t) * 2);
        payload[0] = 'o';
        payload[1] = 'k';
        sendReplyBinary(clientAddr, MSG_ACK, payload);

        if (action.action == 0 || action.action == 1) {
            float px = 100.0f, py = 100.0f;
            if (_playerStates.count(playerId)) {
                px = _playerStates[playerId].x;
                py = _playerStates[playerId].y;
            }
            
            ecs::BulletType bulletType = (action.action == 1) ? ecs::BulletType::SPECIAL : ecs::BulletType::NORMAL;
            float bulletSpeed = (action.action == 1) ? 600.0f : 400.0f;
            
            ecs::EntityId projId = createBulletEntity(px + 20.0f, py, bulletSpeed, 0.0f, 
                                                      bulletType, playerId, true);
            _projectileOwner[projId] = playerId;
            
            std::string bulletTypeStr = (action.action == 1) ? "SPECIAL" : "NORMAL";
            std::cout << "[Server] Spawned " << bulletTypeStr << " projectile #" << projId 
                      << " for Player #" << playerId << " at position (" << (px+20.0f) << "," << py << ")" << std::endl;

            float sx = px + 20.0f;
            float sy = py;
            std::vector<uint8_t> ev(sizeof(uint32_t) + sizeof(uint8_t) + sizeof(float) * 2);
            size_t off = 0;
            memcpy(ev.data() + off, &projId, sizeof(uint32_t)); off += sizeof(uint32_t);
            uint8_t etype = 3;
            memcpy(ev.data() + off, &etype, sizeof(uint8_t)); off += sizeof(uint8_t);
            memcpy(ev.data() + off, &sx, sizeof(float)); off += sizeof(float);
            memcpy(ev.data() + off, &sy, sizeof(float)); off += sizeof(float);

            if (_playerRoom.count(playerId)) {
                broadcastToRoom(_playerRoom[playerId], ev, MSG_ENTITY_SPAWN);
            }
        }
        return;
    }

    std::string msg;
    if (header.length > 0 && len >= sizeof(MessageHeader) + header.length)
        msg = std::string(reinterpret_cast<const char*>(data.data() + sizeof(MessageHeader)), header.length);

    if (msg == "exit") {
        std::string msgReply = "Vous serez deconnecté";
        std::vector<uint8_t> payload(msgReply.begin(), msgReply.end());
        sendReplyBinary(clientAddr, MSG_ACK, payload);
        
        std::cout << "[Server] Player #" << playerId << " DISCONNECTED from " << addrStr << std::endl;

        if (_playerRoom.count(playerId)) {
            uint32_t roomId = _playerRoom[playerId];
            if (_rooms.count(roomId)) {
                _rooms[roomId].removePlayer(playerId);
                    std::cout << "[Server] Player #" << playerId << " removed from Room #" << roomId << std::endl;

                if (_rooms[roomId].players.empty()) {
                    _rooms.erase(roomId);
                    std::cout << "[Server] Room #" << roomId << " deleted (empty)" << std::endl;
                }
            }
            _playerRoom.erase(playerId);
        }
        
        _clients.erase(playerId);
        _addrToPlayerId.erase(addrStr);
        _playerStates.erase(playerId);
    } else if (!msg.empty()) {
        std::string replyText = "Message '" + msg + "' reçu";
        std::vector<uint8_t> payload(replyText.begin(), replyText.end());
        sendReplyBinary(clientAddr, MSG_ACK, payload);
    }
}

void GameServer::updateEntities(float deltaTime) {
    
    const float playerSpeed = 200.0f;
    for (auto &ps : _playerStates) {
        PlayerState &st = ps.second;
        st.x += st.dirX * playerSpeed * deltaTime;
        st.y += st.dirY * playerSpeed * deltaTime;
        
        if (st.x < 0.0f) st.x = 0.0f;
        if (st.y < 0.0f) st.y = 0.0f;
        if (st.x > 2000.0f) st.x = 2000.0f;
        if (st.y > 2000.0f) st.y = 2000.0f;
    }

    if (_movementSystem) {
        _movementSystem->update(_registry, deltaTime);
    }

    _registry.forEach<ecs::Bullet>([&](ecs::EntityId id, auto components) {
        auto [bullet] = components;
        if (bullet && bullet->updateLifetime(deltaTime) == false) {
            _registry.markForDestruction(id);
        }
    });

    std::vector<ecs::EntityId> bulletIds;
    _registry.forEach<ecs::Transform, ecs::Bullet>([&](ecs::EntityId id, auto components) {
        bulletIds.push_back(id);
    });

    _registry.forEach<ecs::Transform, ecs::Enemy, ecs::Health>([&](ecs::EntityId eid, auto components) {
        auto [transform, enemy, health] = components;
        if (!transform || !enemy || !health || !health->alive) return;
        
        float ex = transform->x;
        float ey = transform->y;
        float ew = transform->width;
        float eh = transform->height;
        
        for (auto bid : bulletIds) {
            auto* bulletComp = _registry.getComponent<ecs::Bullet>(bid);
            auto* bulletTransform = _registry.getComponent<ecs::Transform>(bid);
            if (!bulletComp || !bulletTransform) continue;

            if (!bulletComp->canCollideWith(eid, false)) continue;
            
            float bx = bulletTransform->x;
            float by = bulletTransform->y;
            float bw = bulletTransform->width;
            float bh = bulletTransform->height;

            if (bx < ex + ew && bx + bw > ex && by < ey + eh && by + bh > ey) {
                uint32_t owner = 0;
                if (_projectileOwner.count(bid)) owner = _projectileOwner[bid];
                std::cout << "[Server] COLLISION: Projectile #" << bid << " (owner: Player #" << owner 
                          << ") hit Enemy #" << eid << " at (" << ex << "," << ey << ")" << std::endl;

                health->takeDamage(bulletComp->damage);

                _registry.markForDestruction(bid);
                if (!health->alive) {
                    _registry.markForDestruction(eid);
                }

                auto sendDestroy = [&](ecs::EntityId ent) {
                    std::vector<uint8_t> pl(sizeof(uint32_t));
                    memcpy(pl.data(), &ent, sizeof(uint32_t));
                    broadcast(pl, MSG_ENTITY_DESTROY);
                };

                sendDestroy(bid);
                if (!health->alive) {
                    sendDestroy(eid);

                    float exf = ex + ew/2.0f;
                    float eyf = ey + eh/2.0f;
                    std::vector<uint8_t> ev(sizeof(uint32_t) + sizeof(float) * 2);
                    size_t off = 0;
                    memcpy(ev.data() + off, &eid, sizeof(uint32_t)); off += sizeof(uint32_t);
                    memcpy(ev.data() + off, &exf, sizeof(float)); off += sizeof(float);
                    memcpy(ev.data() + off, &eyf, sizeof(float)); off += sizeof(float);
                    broadcast(ev, MSG_EXPLOSION);
                }

                std::vector<uint8_t> pl2(sizeof(uint32_t) + sizeof(int32_t));
                size_t off2 = 0;
                int32_t newHp32 = static_cast<int32_t>(health->current);
                memcpy(pl2.data() + off2, &eid, sizeof(uint32_t)); off2 += sizeof(uint32_t);
                memcpy(pl2.data() + off2, &newHp32, sizeof(int32_t)); off2 += sizeof(int32_t);
                broadcast(pl2, MSG_HEALTH_UPDATE);

                if (_projectileOwner.count(bid)) _projectileOwner.erase(bid);
            }
        }
    });
}

void GameServer::broadcast(const std::vector<uint8_t>& data) {
    for (auto &c : _clients) {
        sendto(_sockfd, data.data(), data.size(), 0, (const sockaddr*)&c.second, sizeof(c.second));
    }
}

void GameServer::broadcast(const std::vector<uint8_t>& payload, uint32_t messageType) {
    MessageHeader h(messageType, static_cast<uint32_t>(payload.size()), 0);
    std::vector<uint8_t> buffer(sizeof(MessageHeader) + payload.size());
    memcpy(buffer.data(), &h, sizeof(MessageHeader));
    if (!payload.empty()) memcpy(buffer.data() + sizeof(MessageHeader), payload.data(), payload.size());
    broadcast(buffer);
}

void GameServer::broadcastToRoom(uint32_t roomId, const std::vector<uint8_t>& data) {
    if (_rooms.count(roomId) == 0) return;
    
    const Room& room = _rooms.at(roomId);
    for (uint32_t playerId : room.players) {
        if (_clients.count(playerId)) {
            sendto(_sockfd, data.data(), data.size(), 0, 
                   (const sockaddr*)&_clients[playerId], sizeof(_clients[playerId]));
        }
    }
}

void GameServer::broadcastToRoom(uint32_t roomId, const std::vector<uint8_t>& payload, uint32_t messageType) {
    MessageHeader h(messageType, static_cast<uint32_t>(payload.size()), 0);
    std::vector<uint8_t> buffer(sizeof(MessageHeader) + payload.size());
    memcpy(buffer.data(), &h, sizeof(MessageHeader));
    if (!payload.empty()) memcpy(buffer.data() + sizeof(MessageHeader), payload.data(), payload.size());
    broadcastToRoom(roomId, buffer);
}

std::vector<uint32_t> GameServer::clientsInRoom(uint32_t roomId) const {
    std::vector<uint32_t> result;
    if (_rooms.count(roomId)) {
        const Room& room = _rooms.at(roomId);
        result = room.players;
    }
    return result;
}
