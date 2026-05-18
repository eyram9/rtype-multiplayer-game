#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <string>
#include "components/Button.hpp"
#include "GameState.hpp"

struct RoomInfo {
    uint32_t id;
    std::string name;
    uint8_t playerCount;
};

class Network;

class RoomMenu {
public:
    RoomMenu(sf::RenderWindow& window, Network* network);
    ~RoomMenu() = default;
    
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void draw();
    
    AppState getSelectedAction() const { return _selectedAction; }
    void resetAction() { _selectedAction = AppState::ROOM_MENU; }
    bool isRoomJoined() const { return _roomJoined; }
    uint32_t getJoinedRoomId() const { return _joinedRoomId; }
    
    void processNetworkMessages();

private:
    void setupButtons();
    void setupBackground();
    void onCreateRoomClicked();
    void onRefreshClicked();
    void onBackClicked();
    void onJoinRoomClicked(uint32_t roomId);
    
    void updateRoomList();

private:
    sf::RenderWindow& _window;
    Network* _network;
    
    sf::Sprite _backgroundSprite;
    sf::Texture _backgroundTexture;
    sf::Font _font;
    sf::Text _titleText;
    
    std::vector<std::shared_ptr<Button>> _buttons;
    std::shared_ptr<Button> _createRoomButton;
    std::shared_ptr<Button> _refreshButton;
    std::shared_ptr<Button> _backButton;
    
    std::vector<RoomInfo> _rooms;
    std::vector<std::shared_ptr<Button>> _roomButtons;
    
    AppState _selectedAction;
    int _selectedButtonIndex;
    
    bool _roomJoined;
    uint32_t _joinedRoomId;
    float _refreshTimer;
    static constexpr float REFRESH_INTERVAL = 2.0f; 
};

