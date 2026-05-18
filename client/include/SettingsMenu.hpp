#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "components/Button.hpp"
#include "GameState.hpp"
#include "AudioManager.hpp"
#include "MusicManager.hpp"

class SettingsMenu {
public:
    SettingsMenu(sf::RenderWindow& window, AudioManager* audioManager = nullptr, MusicManager* musicManager = nullptr);
    ~SettingsMenu() = default;
    
    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void draw();
    
    AppState getSelectedAction() const { return _selectedAction; }
    void resetAction() { _selectedAction = AppState::SETTINGS_MENU; }
    
    int getDifficultyLevel() const { return _difficultyLevel; }
    void setDifficultyLevel(int level) { _difficultyLevel = level; updateDisplayValues(); }

    void setAudioManager(AudioManager* audioManager) { _audioManager = audioManager; syncFromAudioManager(); }
    void setMusicManager(MusicManager* musicManager) { _musicManager = musicManager; syncFromMusicManager(); }

private:
    void setupUI();
    void setupButtons();

    void onMasterVolumeUpClicked();
    void onMasterVolumeDownClicked();
    void onMusicVolumeUpClicked();
    void onMusicVolumeDownClicked();
    void onSFXVolumeUpClicked();
    void onSFXVolumeDownClicked();

    void onDifficultyClicked();
    void onControlsClicked();

    void onMenuMusicPrevClicked();
    void onMenuMusicNextClicked();
    void onCombatMusicPrevClicked();
    void onCombatMusicNextClicked();
    void onBossMusicPrevClicked();
    void onBossMusicNextClicked();
    void onShuffleClicked();

    void onBackClicked();

    void updateDisplayValues();
    void updateNowPlayingWidget();
    void syncFromAudioManager();
    void syncFromMusicManager();
    void drawVolumeBar(float x, float y, float width, float height, float volumePercent);
    void drawNowPlayingWidget();
    void drawSectionBox(float x, float y, float width, float height, const std::string& title, const sf::Color& color);

private:
    sf::RenderWindow& _window;
    sf::Font _font;
    sf::Text _titleText;

    int _masterVolumeLevel;
    int _musicVolumeLevel;
    int _sfxVolumeLevel;
    int _difficultyLevel;
    
    std::vector<std::shared_ptr<Button>> _buttons;
    std::vector<sf::Text> _labels;
    std::vector<sf::Text> _valueTexts;

    std::shared_ptr<Button> _masterVolumeUpButton;
    std::shared_ptr<Button> _masterVolumeDownButton;
    std::shared_ptr<Button> _musicVolumeUpButton;
    std::shared_ptr<Button> _musicVolumeDownButton;
    std::shared_ptr<Button> _sfxVolumeUpButton;
    std::shared_ptr<Button> _sfxVolumeDownButton;

    std::shared_ptr<Button> _difficultyButton;
    std::shared_ptr<Button> _controlsButton;

    std::shared_ptr<Button> _menuMusicPrevButton;
    std::shared_ptr<Button> _menuMusicNextButton;
    std::shared_ptr<Button> _combatMusicPrevButton;
    std::shared_ptr<Button> _combatMusicNextButton;
    std::shared_ptr<Button> _bossMusicPrevButton;
    std::shared_ptr<Button> _bossMusicNextButton;
    std::shared_ptr<Button> _shuffleButton;

    std::shared_ptr<Button> _backButton;

    sf::Text _nowPlayingTitle;
    sf::Text _nowPlayingTrack;
    sf::RectangleShape _progressBarBackground;
    sf::RectangleShape _progressBarFill;
    
    AppState _selectedAction;
    int _selectedButtonIndex;
    
    const std::vector<std::string> _difficultyNames = {"EASY", "NORMAL", "HARD"};

    AudioManager* _audioManager {nullptr};
    MusicManager* _musicManager {nullptr};
}; 