#include "Network.hpp"
#include <iostream>
#include <cstring>
#include <unistd.h>

static Network* g_clientNetwork = nullptr;

Network::Network() : _sockfd(-1), _connected(false), _playerId(0), _currentRoomId(0) {
    memset(&_serverAddr, 0, sizeof(_serverAddr));
}

Network::~Network() {
    disconnect();
}

bool Network::connect(const std::string& host, int port) {
    _sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (_sockfd < 0) {
        std::cerr << "Failed to create socket" << std::endl;
        return false;
    }

    _serverAddr.sin_family = AF_INET;
    _serverAddr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, host.c_str(), &_serverAddr.sin_addr) <= 0) {
        std::cerr << "Invalid address: " << host << std::endl;
        close(_sockfd);
        return false;
    }

    _connected = true;
    std::cout << "Connected to server at " << host << ":" << port << std::endl;
    return true;
}

void Network::disconnect() {
    if (_sockfd >= 0) {
        close(_sockfd);
        _sockfd = -1;
    }
    _connected = false;
}

void Network::sendPlayerMovement(float dirX, float dirY) {
    if (!_connected) return;
    
    MessageHeader header(1, sizeof(PlayerMovement), _playerId);
    PlayerMovement movement;
    movement.dirX = dirX;
    movement.dirY = dirY;
    
    std::vector<uint8_t> data(sizeof(MessageHeader) + sizeof(PlayerMovement));
    memcpy(data.data(), &header, sizeof(MessageHeader));
    memcpy(data.data() + sizeof(MessageHeader), &movement, sizeof(PlayerMovement));
    
    sendMessage(data);
}

void Network::sendPlayerAction(uint8_t action) {
    if (!_connected) return;
    
    MessageHeader header(2, sizeof(PlayerAction), _playerId);
    PlayerAction playerAction;
    playerAction.action = action;
    
    std::vector<uint8_t> data(sizeof(MessageHeader) + sizeof(PlayerAction));
    memcpy(data.data(), &header, sizeof(MessageHeader));
    memcpy(data.data() + sizeof(MessageHeader), &playerAction, sizeof(PlayerAction));
    
    sendMessage(data);
}

void Network::sendMessage(const std::string& message) {
    if (!_connected) return;
    
    MessageHeader header(0, message.length(), _playerId);
    std::vector<uint8_t> data(sizeof(MessageHeader) + message.length());
    memcpy(data.data(), &header, sizeof(MessageHeader));
    memcpy(data.data() + sizeof(MessageHeader), message.c_str(), message.length());
    
    sendMessage(data);
}

void Network::createRoom(const std::string& roomName) {
    if (!_connected) return;
    
    std::string name = roomName.empty() ? "Room" : roomName;
    MessageHeader header(MSG_CREATE_ROOM, name.length(), _playerId);
    std::vector<uint8_t> data(sizeof(MessageHeader) + name.length());
    memcpy(data.data(), &header, sizeof(MessageHeader));
    memcpy(data.data() + sizeof(MessageHeader), name.c_str(), name.length());
    
    sendMessage(data);
}

void Network::joinRoom(uint32_t roomId) {
    if (!_connected) return;
    
    MessageHeader header(MSG_JOIN_ROOM, sizeof(uint32_t), _playerId);
    std::vector<uint8_t> data(sizeof(MessageHeader) + sizeof(uint32_t));
    memcpy(data.data(), &header, sizeof(MessageHeader));
    memcpy(data.data() + sizeof(MessageHeader), &roomId, sizeof(uint32_t));
    
    sendMessage(data);
}

void Network::listRooms() {
    if (!_connected) return;
    
    MessageHeader header(MSG_LIST_ROOMS, 0, _playerId);
    std::vector<uint8_t> data(sizeof(MessageHeader));
    memcpy(data.data(), &header, sizeof(MessageHeader));
    
    sendMessage(data);
}

bool Network::sendMessage(const std::vector<uint8_t>& data) {
    if (!_connected) return false;
    
    ssize_t sent = sendto(_sockfd, data.data(), data.size(), 0, 
                         (const sockaddr*)&_serverAddr, sizeof(_serverAddr));
    return sent == static_cast<ssize_t>(data.size());
}

bool Network::receiveMessage(std::string& message) {
    std::vector<uint8_t> data;
    if (!receiveData(data)) return false;
    
    if (data.size() < sizeof(MessageHeader)) return false;
    
    MessageHeader header;
    memcpy(&header, data.data(), sizeof(MessageHeader));
    
    if (header.length > 0 && data.size() >= sizeof(MessageHeader) + header.length) {
        message = std::string(reinterpret_cast<const char*>(data.data() + sizeof(MessageHeader)), header.length);
        return true;
    }
    
    return false;
}

bool Network::receiveGameState(GameState& state) {
    std::vector<uint8_t> data;
    if (!receiveData(data)) return false;
    
    if (data.size() < sizeof(MessageHeader)) return false;
    
    MessageHeader header;
    memcpy(&header, data.data(), sizeof(MessageHeader));
    
    if (header.type == MSG_GAME_STATE_UPDATE) {
        
        size_t offset = sizeof(MessageHeader);
        if (data.size() < offset + sizeof(uint32_t) + sizeof(uint16_t)) return false;
        
        uint32_t tick;
        uint16_t entityCount;
        memcpy(&tick, data.data() + offset, sizeof(uint32_t));
        offset += sizeof(uint32_t);
        memcpy(&entityCount, data.data() + offset, sizeof(uint16_t));
        
        state.playerCount = entityCount;
        return true;
    }
    
    return false;
}

bool Network::receiveData(std::vector<uint8_t>& data, size_t maxSize) {
    if (!_connected || _sockfd < 0) return false;
    
    data.resize(maxSize);
    socklen_t len = sizeof(_serverAddr);
    ssize_t received = recvfrom(_sockfd, data.data(), maxSize, MSG_DONTWAIT, 
                                (sockaddr*)&_serverAddr, &len);
    
    if (received > 0) {
        data.resize(received);
        return true;
    }
    
    return false;
}

void Network::sendPlayerMove(int playerId, float x, float y) {
    if (g_clientNetwork) {
        g_clientNetwork->sendPlayerMovement(x, y);
    }
}

void Network::sendShootRequest(int playerId, float x, float y) {
    if (g_clientNetwork) {
        g_clientNetwork->sendPlayerAction(0); 
    }
}

void Network::initializeClient(const std::string& host, int port) {
    if (!g_clientNetwork) {
        g_clientNetwork = new Network();
        g_clientNetwork->connect(host, port);
    }
}

void Network::cleanupClient() {
    if (g_clientNetwork) {
        delete g_clientNetwork;
        g_clientNetwork = nullptr;
    }
}