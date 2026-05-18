#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

constexpr uint32_t MSG_CONNECT = 0;
constexpr uint32_t MSG_PLAYER_MOVEMENT = 1;
constexpr uint32_t MSG_PLAYER_ACTION = 2;
constexpr uint32_t MSG_CONNECT_ACK = 100;
constexpr uint32_t MSG_ACK = 101;
constexpr uint32_t MSG_GAME_STATE_UPDATE = 10;
constexpr uint32_t MSG_CREATE_ROOM = 20;
constexpr uint32_t MSG_JOIN_ROOM = 21;
constexpr uint32_t MSG_LIST_ROOMS = 22;
constexpr uint32_t MSG_ROOM_CREATED = 30;
constexpr uint32_t MSG_ROOM_JOINED = 31;
constexpr uint32_t MSG_ROOM_LIST = 32;
constexpr uint32_t MSG_ENTITY_SPAWN = 200;
constexpr uint32_t MSG_ENTITY_DESTROY = 201;
constexpr uint32_t MSG_HEALTH_UPDATE = 202;
constexpr uint32_t MSG_EXPLOSION = 203;

struct MessageHeader {
    uint32_t type;
    uint32_t length;
    uint32_t playerId;
    
    MessageHeader(uint32_t t = 0, uint32_t l = 0, uint32_t p = 0) 
        : type(t), length(l), playerId(p) {}
};

struct PlayerMovement {
    float dirX;
    float dirY;
    
    static PlayerMovement deserialize(const uint8_t* data) {
        PlayerMovement move;
        std::memcpy(&move.dirX, data, sizeof(float));
        std::memcpy(&move.dirY, data + sizeof(float), sizeof(float));
        return move;
    }
    
    std::vector<uint8_t> serialize() const {
        std::vector<uint8_t> data(sizeof(float) * 2);
        std::memcpy(data.data(), &dirX, sizeof(float));
        std::memcpy(data.data() + sizeof(float), &dirY, sizeof(float));
        return data;
    }
};

struct PlayerAction {
    uint8_t action; 
    
    static PlayerAction deserialize(const uint8_t* data) {
        PlayerAction action;
        action.action = data[0];
        return action;
    }
    
    std::vector<uint8_t> serialize() const {
        return std::vector<uint8_t>(1, action);
    }
};

struct GameState {
    uint32_t playerCount;
    
};

class Network {
public:
    Network();
    ~Network();
    
    bool connect(const std::string& host, int port);
    void disconnect();
    bool isConnected() const { return _connected; }
    
    void sendPlayerMovement(float dirX, float dirY);
    void sendPlayerAction(uint8_t action);
    void sendMessage(const std::string& message);

    void createRoom(const std::string& roomName = "");
    void joinRoom(uint32_t roomId);
    void listRooms();
    
    bool receiveMessage(std::string& message);
    bool receiveGameState(GameState& state);
    bool receiveData(std::vector<uint8_t>& data, size_t maxSize = 4096);
    
    uint32_t getPlayerId() const { return _playerId; }
    void setPlayerId(uint32_t id) { _playerId = id; }
    
    uint32_t getCurrentRoomId() const { return _currentRoomId; }
    
    static void sendPlayerMove(int playerId, float x, float y);
    static void sendShootRequest(int playerId, float x, float y);
    static void initializeClient(const std::string& host, int port);
    static void cleanupClient();

private:
    int _sockfd;
    sockaddr_in _serverAddr;
    bool _connected;
    uint32_t _playerId;
    uint32_t _currentRoomId;
    
    bool sendMessage(const std::vector<uint8_t>& data);
};