#pragma once

namespace ecs {

struct Player {
    
    int playerId {0};
    
    float speed {200.0f};
    
    float windowWidth {1024.0f};
    float windowHeight {768.0f};
    
    bool moveLeft {false};
    bool moveRight {false};
    bool moveUp {false};
    bool moveDown {false};
    bool shoot {false};
    bool shootSpecial {false};
    
    Player(int id = 0, float playerSpeed = 200.0f) 
        : playerId(id), speed(playerSpeed) {}
    
    Player(int id, float windowW, float windowH) 
        : playerId(id), windowWidth(windowW), windowHeight(windowH) {}
    
    void setWindowBounds(float width, float height) {
        windowWidth = width;
        windowHeight = height;
    }
    
    void resetInputState() {
        moveLeft = false;
        moveRight = false;
        moveUp = false;
        moveDown = false;
        shoot = false;
        shootSpecial = false;
    }
    
    bool hasMovementInput() const {
        return moveLeft || moveRight || moveUp || moveDown;
    }
    
    bool hasShootingInput() const {
        return shoot || shootSpecial;
    }
};

} 