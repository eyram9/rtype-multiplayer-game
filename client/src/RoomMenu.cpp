#include "RoomMenu.hpp"
#include "../../engine/include/Network.hpp"
#include <iostream>
#include <cstring>

RoomMenu::RoomMenu(sf::RenderWindow& window, Network* network)
    : _window(window), _network(network), _selectedAction(AppState::ROOM_MENU),
      _selectedButtonIndex(0), _roomJoined(false), _joinedRoomId(0), _refreshTimer(0.0f) {
    
    setupBackground();
    setupButtons();

    if (_network) {
        _network->listRooms();
    }
}

void RoomMenu::setupBackground() {
    if (_backgroundTexture.loadFromFile("assets/textures/menu_background.png")) {
        _backgroundSprite.setTexture(_backgroundTexture);
        
        sf::Vector2u textureSize = _backgroundTexture.getSize();
        sf::Vector2u windowSize = _window.getSize();
        
        float scaleX = static_cast<float>(windowSize.x) / textureSize.x;
        float scaleY = static_cast<float>(windowSize.y) / textureSize.y;
        _backgroundSprite.setScale(scaleX, scaleY);
    }
    
    if (!_font.loadFromFile("assets/fonts/Breaking Road.ttf")) {
        std::cerr << "Warning: Could not load font for room menu" << std::endl;
    }
    
    _titleText.setString("ROOMS");
    _titleText.setFont(_font);
    _titleText.setCharacterSize(72);
    _titleText.setFillColor(sf::Color::White);
    _titleText.setStyle(sf::Text::Bold);
    
    sf::FloatRect titleBounds = _titleText.getLocalBounds();
    _titleText.setPosition(
        (1024 - titleBounds.width) / 2.0f,
        50.0f
    );
}

void RoomMenu::setupButtons() {
    float windowWidth = 1024.0f;
    float startY = 150.0f;
    float buttonWidth = 200.0f;
    float buttonHeight = 50.0f;
    float buttonX = (windowWidth - buttonWidth) / 2.0f;
    float buttonSpacing = 60.0f;
    
    _createRoomButton = std::make_shared<Button>();
    _createRoomButton->setPosition(buttonX, startY);
    _createRoomButton->setSize(buttonWidth, buttonHeight);
    _createRoomButton->setText("CREATE ROOM");
    _createRoomButton->setColors(sf::Color(70, 130, 180), sf::Color(100, 149, 237), sf::Color::White);
    _buttons.push_back(_createRoomButton);
    
    _refreshButton = std::make_shared<Button>();
    _refreshButton->setPosition(buttonX, startY + buttonSpacing);
    _refreshButton->setSize(buttonWidth, buttonHeight);
    _refreshButton->setText("REFRESH");
    _refreshButton->setColors(sf::Color(255, 165, 0), sf::Color(255, 200, 0), sf::Color::White);
    _buttons.push_back(_refreshButton);
    
    _backButton = std::make_shared<Button>();
    _backButton->setPosition(buttonX, startY + 2 * buttonSpacing);
    _backButton->setSize(buttonWidth, buttonHeight);
    _backButton->setText("BACK");
    _backButton->setColors(sf::Color(70, 130, 180), sf::Color(100, 149, 237), sf::Color::White);
    _buttons.push_back(_backButton);
    
    if (!_buttons.empty()) {
        _buttons[_selectedButtonIndex]->setHighlighted(true);
    }
}

void RoomMenu::onCreateRoomClicked() {
    if (_network) {
        _network->createRoom("Room " + std::to_string(_network->getPlayerId()));
        std::cout << "[Client] Creating room..." << std::endl;
    }
}

void RoomMenu::onRefreshClicked() {
    if (_network) {
        _network->listRooms();
        std::cout << "[Client] Refreshing room list..." << std::endl;
    }
}

void RoomMenu::onBackClicked() {
    _selectedAction = AppState::MAIN_MENU;
}

void RoomMenu::onJoinRoomClicked(uint32_t roomId) {
    if (_network && !_roomJoined) {
        _network->joinRoom(roomId);
        std::cout << "[Client] Joining room #" << roomId << "..." << std::endl;
    }
}

void RoomMenu::updateRoomList() {
    _roomButtons.clear();
    
    float startY = 400.0f;
    float buttonWidth = 400.0f;
    float buttonHeight = 40.0f;
    float buttonX = (1024.0f - buttonWidth) / 2.0f;
    float buttonSpacing = 50.0f;
    
    for (size_t i = 0; i < _rooms.size(); ++i) {
        const RoomInfo& room = _rooms[i];
        auto roomButton = std::make_shared<Button>();
        roomButton->setPosition(buttonX, startY + i * buttonSpacing);
        roomButton->setSize(buttonWidth, buttonHeight);
        
        std::string roomText = room.name + " (" + std::to_string(room.playerCount) + "/4)";
        roomButton->setText(roomText);
        roomButton->setColors(sf::Color(50, 150, 50), sf::Color(70, 200, 70), sf::Color::White);
        
        _roomButtons.push_back(roomButton);
    }
}

void RoomMenu::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Up) {
            if (_selectedButtonIndex > 0) {
                _buttons[_selectedButtonIndex]->setHighlighted(false);
                _selectedButtonIndex--;
                _buttons[_selectedButtonIndex]->setHighlighted(true);
            }
        } else if (event.key.code == sf::Keyboard::Down) {
            if (_selectedButtonIndex < static_cast<int>(_buttons.size() - 1)) {
                _buttons[_selectedButtonIndex]->setHighlighted(false);
                _selectedButtonIndex++;
                _buttons[_selectedButtonIndex]->setHighlighted(true);
            }
        } else if (event.key.code == sf::Keyboard::Enter || event.key.code == sf::Keyboard::Space) {
            if (_selectedButtonIndex == 0) {
                onCreateRoomClicked();
            } else if (_selectedButtonIndex == 1) {
                onRefreshClicked();
            } else if (_selectedButtonIndex == 2) {
                onBackClicked();
            }
        }
    }

    if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left) {
        sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), static_cast<float>(event.mouseButton.y));
        
        for (size_t i = 0; i < _roomButtons.size() && i < _rooms.size(); ++i) {
            if (_roomButtons[i]->contains(mousePos)) {
                onJoinRoomClicked(_rooms[i].id);
                break;
            }
        }
    }
}

void RoomMenu::update(float deltaTime) {
    _refreshTimer += deltaTime;
    if (_refreshTimer >= REFRESH_INTERVAL) {
        _refreshTimer = 0.0f;
        if (_network && !_roomJoined) {
            _network->listRooms();
        }
    }
    
    processNetworkMessages();
}

void RoomMenu::processNetworkMessages() {
    if (!_network) return;
    
    std::vector<uint8_t> data;
    while (_network->receiveData(data)) {
        if (data.size() < sizeof(MessageHeader)) continue;
        
        MessageHeader header;
        memcpy(&header, data.data(), sizeof(MessageHeader));

        if (header.type == MSG_ROOM_CREATED) {
            if (data.size() >= sizeof(MessageHeader) + sizeof(uint32_t) + sizeof(uint16_t)) {
                size_t offset = sizeof(MessageHeader);
                uint32_t roomId;
                uint16_t nameLen;
                
                memcpy(&roomId, data.data() + offset, sizeof(uint32_t)); offset += sizeof(uint32_t);
                memcpy(&nameLen, data.data() + offset, sizeof(uint16_t)); offset += sizeof(uint16_t);
                
                if (data.size() >= offset + nameLen) {
                    std::string roomName(reinterpret_cast<const char*>(data.data() + offset), nameLen);
                    std::cout << "[Client] Room created: #" << roomId << " '" << roomName << "'" << std::endl;
                    _joinedRoomId = roomId;
                    _roomJoined = true;
                    _selectedAction = AppState::PLAYING;
                }
            }
            continue;
        }

        if (header.type == MSG_ROOM_JOINED) {
            if (data.size() >= sizeof(MessageHeader) + sizeof(uint32_t) + sizeof(uint16_t)) {
                size_t offset = sizeof(MessageHeader);
                uint32_t roomId;
                uint16_t nameLen;
                
                memcpy(&roomId, data.data() + offset, sizeof(uint32_t)); offset += sizeof(uint32_t);
                memcpy(&nameLen, data.data() + offset, sizeof(uint16_t)); offset += sizeof(uint16_t);
                
                if (data.size() >= offset + nameLen) {
                    std::string roomName(reinterpret_cast<const char*>(data.data() + offset), nameLen);
                    std::cout << "[Client] Joined room: #" << roomId << " '" << roomName << "'" << std::endl;
                    _joinedRoomId = roomId;
                    _roomJoined = true;
                    _selectedAction = AppState::PLAYING;
                }
            }
            continue;
        }

        if (header.type == MSG_ROOM_LIST) {
            if (data.size() >= sizeof(MessageHeader) + sizeof(uint16_t)) {
                size_t offset = sizeof(MessageHeader);
                uint16_t roomCount;
                memcpy(&roomCount, data.data() + offset, sizeof(uint16_t)); offset += sizeof(uint16_t);
                
                _rooms.clear();
                for (uint16_t i = 0; i < roomCount && offset + sizeof(uint32_t) + sizeof(uint16_t) <= data.size(); ++i) {
                    uint32_t roomId;
                    uint16_t nameLen;
                    
                    memcpy(&roomId, data.data() + offset, sizeof(uint32_t)); offset += sizeof(uint32_t);
                    memcpy(&nameLen, data.data() + offset, sizeof(uint16_t)); offset += sizeof(uint16_t);
                    
                    if (offset + nameLen + sizeof(uint8_t) <= data.size()) {
                        std::string roomName(reinterpret_cast<const char*>(data.data() + offset), nameLen);
                        offset += nameLen;
                        
                        uint8_t playerCount;
                        memcpy(&playerCount, data.data() + offset, sizeof(uint8_t)); offset += sizeof(uint8_t);
                        
                        RoomInfo room;
                        room.id = roomId;
                        room.name = roomName;
                        room.playerCount = playerCount;
                        _rooms.push_back(room);
                    }
                }
                
                updateRoomList();
                std::cout << "[Client] Received " << _rooms.size() << " rooms" << std::endl;
            }
            continue;
        }
    }
}

void RoomMenu::draw() {
    _window.draw(_backgroundSprite);
    _window.draw(_titleText);
    
    for (auto& button : _buttons) {
        button->draw(_window);
    }

    sf::Text roomsLabel;
    roomsLabel.setFont(_font);
    roomsLabel.setString("Available Rooms:");
    roomsLabel.setCharacterSize(24);
    roomsLabel.setFillColor(sf::Color::White);
    roomsLabel.setPosition(50.0f, 350.0f);
    _window.draw(roomsLabel);
    
    for (auto& roomButton : _roomButtons) {
        roomButton->draw(_window);
    }
    
    if (_roomJoined) {
        sf::Text statusText;
        statusText.setFont(_font);
        statusText.setString("Joined room! Starting game...");
        statusText.setCharacterSize(20);
        statusText.setFillColor(sf::Color::Green);
        statusText.setPosition(350.0f, 700.0f);
        _window.draw(statusText);
    }
}

