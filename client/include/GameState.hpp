#pragma once

enum class AppState {
    MAIN_MENU,
    ROOM_MENU,
    SETTINGS_MENU,
    TUTORIAL,
    PLAYING,
    PAUSED,
    GAME_OVER
};

class GameStateManager {
public:
    GameStateManager() : _currentState(AppState::MAIN_MENU) {}
    
    void setState(AppState state) {
        _previousState = _currentState;
        _currentState = state;
    }
    
    AppState getCurrentState() const {
        return _currentState;
    }
    
    AppState getPreviousState() const {
        return _previousState;
    }
    
    bool isInMenu() const {
        return _currentState == AppState::MAIN_MENU || 
               _currentState == AppState::ROOM_MENU ||
               _currentState == AppState::SETTINGS_MENU ||
               _currentState == AppState::TUTORIAL;
    }
    
    bool isPlaying() const {
        return _currentState == AppState::PLAYING;
    }

private:
    AppState _currentState;
    AppState _previousState;
}; 