#include "SettingsMenu.hpp"
#include <iostream>
#include <cmath>

SettingsMenu::SettingsMenu(sf::RenderWindow& window, AudioManager* audioManager, MusicManager* musicManager) 
    : _window(window), _selectedAction(AppState::SETTINGS_MENU), 
      _selectedButtonIndex(0), _masterVolumeLevel(7), _musicVolumeLevel(7), 
      _sfxVolumeLevel(7), _difficultyLevel(1) {
    
    _audioManager = audioManager;
    _musicManager = musicManager;
    
    setupUI();
    setupButtons();
    
    if (_audioManager) {
        syncFromAudioManager();
    }
    if (_musicManager) {
        syncFromMusicManager();
    }
    if (!_audioManager && !_musicManager) {
        updateDisplayValues();
    }
}

void SettingsMenu::setupUI() {
    
    if (!_font.loadFromFile("assets/fonts/Breaking Road.ttf")) {
        std::cerr << "Warning: Could not load Breaking Road font for settings, using default font" << std::endl;
    } else {
        std::cout << "Breaking Road font loaded successfully for settings menu" << std::endl;
    }

    _titleText.setString("R-TYPE SETTINGS");
    _titleText.setFont(_font);
    _titleText.setCharacterSize(48);
    _titleText.setFillColor(sf::Color::White);
    _titleText.setStyle(sf::Text::Bold);
    
    sf::FloatRect titleBounds = _titleText.getLocalBounds();
    _titleText.setPosition((1024 - titleBounds.width) / 2.0f, 30.0f);

    _labels.resize(11);
    _valueTexts.resize(11);
    
    std::vector<std::string> labelTexts = {
        "Master Volume:",     
        "Music Volume:",      
        "SFX Volume:",        
        "Difficulty:",        
        "Controls:",          
        "Menu Music:",        
        "Combat Music:",      
        "Boss Music:",        
        "Shuffle Combat:",    
        "",                   
        ""                    
    };

    const float MARGIN_LEFT = 140.0f;          
    const float SECTION_WIDTH = 600.0f;        
    const float LABEL_WIDTH = 160.0f;          
    const float VALUE_OFFSET = LABEL_WIDTH + 20.0f;  
    const float BUTTON_OFFSET = 480.0f;        
    const float ROW_SPACING = 48.0f;           
    const float SECTION_SPACING = 24.0f;       

    float audioY = 150.0f;                     
    float gameplayY = audioY + 190.0f + SECTION_SPACING;  
    float musicY = gameplayY + 130.0f + SECTION_SPACING;  

    for (size_t i = 0; i < 3; ++i) {
        float rowY = audioY + i * ROW_SPACING;

        _labels[i].setString(labelTexts[i]);
        _labels[i].setFont(_font);
        _labels[i].setCharacterSize(18);
        _labels[i].setFillColor(sf::Color::White);
        _labels[i].setPosition(MARGIN_LEFT, rowY);

        _valueTexts[i].setFont(_font);
        _valueTexts[i].setCharacterSize(18);
        _valueTexts[i].setFillColor(sf::Color::Yellow);
        _valueTexts[i].setPosition(MARGIN_LEFT + VALUE_OFFSET, rowY);
    }

    for (size_t i = 3; i < 5; ++i) {
        float rowY = gameplayY + (i - 3) * ROW_SPACING;

        _labels[i].setString(labelTexts[i]);
        _labels[i].setFont(_font);
        _labels[i].setCharacterSize(18);
        _labels[i].setFillColor(sf::Color::White);
        _labels[i].setPosition(MARGIN_LEFT, rowY);

        _valueTexts[i].setFont(_font);
        _valueTexts[i].setCharacterSize(18);
        _valueTexts[i].setFillColor(sf::Color::Yellow);
        _valueTexts[i].setPosition(MARGIN_LEFT + VALUE_OFFSET, rowY);
    }

    const float MUSIC_WIDGET_HEIGHT = 45.0f;  
    
    for (size_t i = 5; i < 9; ++i) {
        float rowY = musicY + MUSIC_WIDGET_HEIGHT + (i - 5) * ROW_SPACING;

        _labels[i].setString(labelTexts[i]);
        _labels[i].setFont(_font);
        _labels[i].setCharacterSize(18);
        _labels[i].setFillColor(sf::Color::White);
        _labels[i].setPosition(MARGIN_LEFT, rowY);

        _valueTexts[i].setFont(_font);
        _valueTexts[i].setCharacterSize(18);
        _valueTexts[i].setFillColor(sf::Color::Yellow);
        _valueTexts[i].setPosition(MARGIN_LEFT + VALUE_OFFSET, rowY);
    }

    _nowPlayingTitle.setString("Now Playing:");
    _nowPlayingTitle.setFont(_font);
    _nowPlayingTitle.setCharacterSize(16);
    _nowPlayingTitle.setFillColor(sf::Color(150, 200, 255));
    _nowPlayingTitle.setPosition(MARGIN_LEFT, musicY);

    _nowPlayingTrack.setFont(_font);
    _nowPlayingTrack.setCharacterSize(14);
    _nowPlayingTrack.setFillColor(sf::Color::White);
    _nowPlayingTrack.setPosition(MARGIN_LEFT + 120.0f, musicY);

    const float PROGRESS_BAR_WIDTH = 400.0f;
    _progressBarBackground.setSize(sf::Vector2f(PROGRESS_BAR_WIDTH, 8.0f));
    _progressBarBackground.setPosition(MARGIN_LEFT, musicY + 22.0f);
    _progressBarBackground.setFillColor(sf::Color(50, 50, 50));
    
    _progressBarFill.setSize(sf::Vector2f(0.0f, 8.0f));
    _progressBarFill.setPosition(MARGIN_LEFT, musicY + 22.0f);
    _progressBarFill.setFillColor(sf::Color(100, 200, 255));
}

void SettingsMenu::setupButtons() {

    const float MARGIN_LEFT = 140.0f;
    const float BUTTON_OFFSET = 480.0f;        
    const float ROW_SPACING = 48.0f;
    const float SECTION_SPACING = 24.0f;
    const float MUSIC_WIDGET_HEIGHT = 45.0f;

    const float BUTTON_WIDTH = 45.0f;
    const float BUTTON_HEIGHT = 32.0f;
    const float SMALL_BUTTON_WIDTH = 35.0f;
    const float BUTTON_SPACING = 8.0f;         

    float audioY = 150.0f;
    float gameplayY = audioY + 190.0f + SECTION_SPACING;
    float musicY = gameplayY + 130.0f + SECTION_SPACING;
    
    _buttons.clear();

    float buttonX = MARGIN_LEFT + BUTTON_OFFSET;

    float row0Y = audioY - 3;  
    _masterVolumeDownButton = std::make_shared<Button>();
    _masterVolumeDownButton->setPosition(buttonX, row0Y);
    _masterVolumeDownButton->setSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    _masterVolumeDownButton->setText("-");
    _masterVolumeDownButton->setColors(sf::Color(180, 70, 70), sf::Color(220, 100, 100), sf::Color::White);
    _buttons.push_back(_masterVolumeDownButton);
    
    _masterVolumeUpButton = std::make_shared<Button>();
    _masterVolumeUpButton->setPosition(buttonX + BUTTON_WIDTH + BUTTON_SPACING, row0Y);
    _masterVolumeUpButton->setSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    _masterVolumeUpButton->setText("+");
    _masterVolumeUpButton->setColors(sf::Color(70, 180, 70), sf::Color(100, 220, 100), sf::Color::White);
    _buttons.push_back(_masterVolumeUpButton);

    float row1Y = audioY + ROW_SPACING - 3;
    _musicVolumeDownButton = std::make_shared<Button>();
    _musicVolumeDownButton->setPosition(buttonX, row1Y);
    _musicVolumeDownButton->setSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    _musicVolumeDownButton->setText("-");
    _musicVolumeDownButton->setColors(sf::Color(180, 70, 70), sf::Color(220, 100, 100), sf::Color::White);
    _buttons.push_back(_musicVolumeDownButton);
    
    _musicVolumeUpButton = std::make_shared<Button>();
    _musicVolumeUpButton->setPosition(buttonX + BUTTON_WIDTH + BUTTON_SPACING, row1Y);
    _musicVolumeUpButton->setSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    _musicVolumeUpButton->setText("+");
    _musicVolumeUpButton->setColors(sf::Color(70, 180, 70), sf::Color(100, 220, 100), sf::Color::White);
    _buttons.push_back(_musicVolumeUpButton);

    float row2Y = audioY + 2 * ROW_SPACING - 3;
    _sfxVolumeDownButton = std::make_shared<Button>();
    _sfxVolumeDownButton->setPosition(buttonX, row2Y);
    _sfxVolumeDownButton->setSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    _sfxVolumeDownButton->setText("-");
    _sfxVolumeDownButton->setColors(sf::Color(180, 70, 70), sf::Color(220, 100, 100), sf::Color::White);
    _buttons.push_back(_sfxVolumeDownButton);
    
    _sfxVolumeUpButton = std::make_shared<Button>();
    _sfxVolumeUpButton->setPosition(buttonX + BUTTON_WIDTH + BUTTON_SPACING, row2Y);
    _sfxVolumeUpButton->setSize(BUTTON_WIDTH, BUTTON_HEIGHT);
    _sfxVolumeUpButton->setText("+");
    _sfxVolumeUpButton->setColors(sf::Color(70, 180, 70), sf::Color(100, 220, 100), sf::Color::White);
    _buttons.push_back(_sfxVolumeUpButton);

    const float WIDE_BUTTON_WIDTH = 85.0f;

    float gameplayRow0Y = gameplayY - 3;
    _difficultyButton = std::make_shared<Button>();
    _difficultyButton->setPosition(buttonX, gameplayRow0Y);
    _difficultyButton->setSize(WIDE_BUTTON_WIDTH, BUTTON_HEIGHT);
    _difficultyButton->setText("CHANGE");
    _difficultyButton->setColors(sf::Color(70, 130, 180), sf::Color(100, 149, 237), sf::Color::White);
    _buttons.push_back(_difficultyButton);

    float gameplayRow1Y = gameplayY + ROW_SPACING - 3;
    _controlsButton = std::make_shared<Button>();
    _controlsButton->setPosition(buttonX, gameplayRow1Y);
    _controlsButton->setSize(WIDE_BUTTON_WIDTH, BUTTON_HEIGHT);
    _controlsButton->setText("EDIT");
    _controlsButton->setColors(sf::Color(70, 130, 180), sf::Color(100, 149, 237), sf::Color::White);
    _buttons.push_back(_controlsButton);

    float musicRow0Y = musicY + MUSIC_WIDGET_HEIGHT - 3;

    _menuMusicPrevButton = std::make_shared<Button>();
    _menuMusicPrevButton->setPosition(buttonX, musicRow0Y);
    _menuMusicPrevButton->setSize(SMALL_BUTTON_WIDTH, BUTTON_HEIGHT);
    _menuMusicPrevButton->setText("<");
    _menuMusicPrevButton->setColors(sf::Color(180, 120, 70), sf::Color(220, 150, 100), sf::Color::White);
    _buttons.push_back(_menuMusicPrevButton);
    
    _menuMusicNextButton = std::make_shared<Button>();
    _menuMusicNextButton->setPosition(buttonX + SMALL_BUTTON_WIDTH + BUTTON_SPACING, musicRow0Y);
    _menuMusicNextButton->setSize(SMALL_BUTTON_WIDTH, BUTTON_HEIGHT);
    _menuMusicNextButton->setText(">");
    _menuMusicNextButton->setColors(sf::Color(180, 120, 70), sf::Color(220, 150, 100), sf::Color::White);
    _buttons.push_back(_menuMusicNextButton);

    float musicRow1Y = musicRow0Y + ROW_SPACING;
    _combatMusicPrevButton = std::make_shared<Button>();
    _combatMusicPrevButton->setPosition(buttonX, musicRow1Y);
    _combatMusicPrevButton->setSize(SMALL_BUTTON_WIDTH, BUTTON_HEIGHT);
    _combatMusicPrevButton->setText("<");
    _combatMusicPrevButton->setColors(sf::Color(180, 120, 70), sf::Color(220, 150, 100), sf::Color::White);
    _buttons.push_back(_combatMusicPrevButton);
    
    _combatMusicNextButton = std::make_shared<Button>();
    _combatMusicNextButton->setPosition(buttonX + SMALL_BUTTON_WIDTH + BUTTON_SPACING, musicRow1Y);
    _combatMusicNextButton->setSize(SMALL_BUTTON_WIDTH, BUTTON_HEIGHT);
    _combatMusicNextButton->setText(">");
    _combatMusicNextButton->setColors(sf::Color(180, 120, 70), sf::Color(220, 150, 100), sf::Color::White);
    _buttons.push_back(_combatMusicNextButton);

    float musicRow2Y = musicRow1Y + ROW_SPACING;
    _bossMusicPrevButton = std::make_shared<Button>();
    _bossMusicPrevButton->setPosition(buttonX, musicRow2Y);
    _bossMusicPrevButton->setSize(SMALL_BUTTON_WIDTH, BUTTON_HEIGHT);
    _bossMusicPrevButton->setText("<");
    _bossMusicPrevButton->setColors(sf::Color(180, 120, 70), sf::Color(220, 150, 100), sf::Color::White);
    _buttons.push_back(_bossMusicPrevButton);
    
    _bossMusicNextButton = std::make_shared<Button>();
    _bossMusicNextButton->setPosition(buttonX + SMALL_BUTTON_WIDTH + BUTTON_SPACING, musicRow2Y);
    _bossMusicNextButton->setSize(SMALL_BUTTON_WIDTH, BUTTON_HEIGHT);
    _bossMusicNextButton->setText(">");
    _bossMusicNextButton->setColors(sf::Color(180, 120, 70), sf::Color(220, 150, 100), sf::Color::White);
    _buttons.push_back(_bossMusicNextButton);

    float musicRow3Y = musicRow2Y + ROW_SPACING;
    _shuffleButton = std::make_shared<Button>();
    _shuffleButton->setPosition(buttonX, musicRow3Y);
    _shuffleButton->setSize(75.0f, BUTTON_HEIGHT);
    _shuffleButton->setText("TOGGLE");
    _shuffleButton->setColors(sf::Color(120, 180, 70), sf::Color(150, 220, 100), sf::Color::White);
    _buttons.push_back(_shuffleButton);

    const float BACK_BUTTON_WIDTH = 220.0f;
    const float BACK_BUTTON_HEIGHT = 50.0f;
    const float BACK_BUTTON_Y = 700.0f;  
    const float SCREEN_WIDTH = 1024.0f;
    
    _backButton = std::make_shared<Button>();
    _backButton->setPosition((SCREEN_WIDTH - BACK_BUTTON_WIDTH) / 2.0f, BACK_BUTTON_Y);
    _backButton->setSize(BACK_BUTTON_WIDTH, BACK_BUTTON_HEIGHT);
    _backButton->setText("< BACK TO MENU");
    _backButton->setColors(sf::Color(100, 100, 180), sf::Color(130, 130, 220), sf::Color::White);
    _buttons.push_back(_backButton);
    
    if (!_buttons.empty()) {
        _buttons[_selectedButtonIndex]->setHighlighted(true);
    }
}

void SettingsMenu::updateDisplayValues() {
    
    _valueTexts[0].setString(std::to_string(_masterVolumeLevel * 10) + "%");
    _valueTexts[1].setString(std::to_string(_musicVolumeLevel * 10) + "%");
    _valueTexts[2].setString(std::to_string(_sfxVolumeLevel * 10) + "%");

    _valueTexts[3].setString(_difficultyNames[_difficultyLevel]);
    _valueTexts[4].setString("ARROWS + SPACE");

    if (_musicManager) {
        _valueTexts[5].setString(_musicManager->getAssignedTrackTitle(MusicContext::MENU));
        _valueTexts[6].setString(_musicManager->getAssignedTrackTitle(MusicContext::COMBAT));
        _valueTexts[7].setString(_musicManager->getAssignedTrackTitle(MusicContext::BOSS));
        
        bool shuffle = _musicManager->isShuffleCombat();
        _valueTexts[8].setString(shuffle ? "ON" : "OFF");
        _valueTexts[8].setFillColor(shuffle ? sf::Color::Green : sf::Color::Red);
    } else {
        _valueTexts[5].setString("N/A");
        _valueTexts[6].setString("N/A");
        _valueTexts[7].setString("N/A");
        _valueTexts[8].setString("N/A");
    }
    
    updateNowPlayingWidget();
}

void SettingsMenu::updateNowPlayingWidget() {
    if (_musicManager) {
        MusicContext currentContext = _musicManager->getCurrentContext();
        std::string trackTitle = _musicManager->getAssignedTrackTitle(currentContext);

        _nowPlayingTrack.setString(trackTitle);

        AudioManager* audioManager = _musicManager->getAudioManager();
        if (audioManager) {
            float progress = audioManager->getMusicProgress();  
            const float PROGRESS_BAR_WIDTH = 400.0f;  
            _progressBarFill.setSize(sf::Vector2f(PROGRESS_BAR_WIDTH * progress, 8.0f));
        }
    }
}

void SettingsMenu::handleEvent(const sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        switch (event.key.code) {
            case sf::Keyboard::Up:
                _buttons[_selectedButtonIndex]->setHighlighted(false);
                _selectedButtonIndex = (_selectedButtonIndex - 1 + _buttons.size()) % _buttons.size();
                _buttons[_selectedButtonIndex]->setHighlighted(true);
                break;
                
            case sf::Keyboard::Down:
                _buttons[_selectedButtonIndex]->setHighlighted(false);
                _selectedButtonIndex = (_selectedButtonIndex + 1) % _buttons.size();
                _buttons[_selectedButtonIndex]->setHighlighted(true);
                break;
                
            case sf::Keyboard::Enter:
            case sf::Keyboard::Space:
                
                if (_selectedButtonIndex == 0) onMasterVolumeDownClicked();
                else if (_selectedButtonIndex == 1) onMasterVolumeUpClicked();
                else if (_selectedButtonIndex == 2) onMusicVolumeDownClicked();
                else if (_selectedButtonIndex == 3) onMusicVolumeUpClicked();
                else if (_selectedButtonIndex == 4) onSFXVolumeDownClicked();
                else if (_selectedButtonIndex == 5) onSFXVolumeUpClicked();
                else if (_selectedButtonIndex == 6) onDifficultyClicked();
                else if (_selectedButtonIndex == 7) onControlsClicked();
                else if (_selectedButtonIndex == 8) onMenuMusicPrevClicked();
                else if (_selectedButtonIndex == 9) onMenuMusicNextClicked();
                else if (_selectedButtonIndex == 10) onCombatMusicPrevClicked();
                else if (_selectedButtonIndex == 11) onCombatMusicNextClicked();
                else if (_selectedButtonIndex == 12) onBossMusicPrevClicked();
                else if (_selectedButtonIndex == 13) onBossMusicNextClicked();
                else if (_selectedButtonIndex == 14) onShuffleClicked();
                else if (_selectedButtonIndex == 15) onBackClicked();
                break;
                
            case sf::Keyboard::Escape:
                onBackClicked();
                break;
                
            default:
                break;
        }
    }
    
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            sf::Vector2f mousePos(static_cast<float>(event.mouseButton.x), 
                                 static_cast<float>(event.mouseButton.y));
            
            for (size_t i = 0; i < _buttons.size(); ++i) {
                if (_buttons[i]->isClicked(mousePos)) {
                    _buttons[_selectedButtonIndex]->setHighlighted(false);
                    _selectedButtonIndex = i;
                    _buttons[_selectedButtonIndex]->setHighlighted(true);
                    
                    if (i == 0) onMasterVolumeDownClicked();
                    else if (i == 1) onMasterVolumeUpClicked();
                    else if (i == 2) onMusicVolumeDownClicked();
                    else if (i == 3) onMusicVolumeUpClicked();
                    else if (i == 4) onSFXVolumeDownClicked();
                    else if (i == 5) onSFXVolumeUpClicked();
                    else if (i == 6) onDifficultyClicked();
                    else if (i == 7) onControlsClicked();
                    else if (i == 8) onMenuMusicPrevClicked();
                    else if (i == 9) onMenuMusicNextClicked();
                    else if (i == 10) onCombatMusicPrevClicked();
                    else if (i == 11) onCombatMusicNextClicked();
                    else if (i == 12) onBossMusicPrevClicked();
                    else if (i == 13) onBossMusicNextClicked();
                    else if (i == 14) onShuffleClicked();
                    else if (i == 15) onBackClicked();
                    break;
                }
            }
        }
    }
}

void SettingsMenu::update(float deltaTime) {
    for (auto& button : _buttons) {
        button->update(deltaTime);
    }

    updateNowPlayingWidget();
}

void SettingsMenu::draw() {
    _window.clear(sf::Color(15, 25, 40));

    _window.draw(_titleText);

    const float BOX_MARGIN_LEFT = 110.0f;  
    const float BOX_WIDTH = 650.0f;
    const float AUDIO_BOX_Y = 120.0f;
    const float AUDIO_BOX_HEIGHT = 170.0f;
    const float GAMEPLAY_BOX_Y = AUDIO_BOX_Y + AUDIO_BOX_HEIGHT + 34.0f;
    const float GAMEPLAY_BOX_HEIGHT = 120.0f;
    const float MUSIC_BOX_Y = GAMEPLAY_BOX_Y + GAMEPLAY_BOX_HEIGHT + 34.0f;
    const float MUSIC_BOX_HEIGHT = 260.0f;
    
    drawSectionBox(BOX_MARGIN_LEFT, AUDIO_BOX_Y, BOX_WIDTH, AUDIO_BOX_HEIGHT, 
                   "[ AUDIO ]", sf::Color(70, 100, 150, 100));
    drawSectionBox(BOX_MARGIN_LEFT, GAMEPLAY_BOX_Y, BOX_WIDTH, GAMEPLAY_BOX_HEIGHT, 
                   "[ GAMEPLAY ]", sf::Color(100, 150, 70, 100));
    drawSectionBox(BOX_MARGIN_LEFT, MUSIC_BOX_Y, BOX_WIDTH, MUSIC_BOX_HEIGHT, 
                   "[ MUSIC ]", sf::Color(150, 100, 150, 100));

    for (size_t i = 0; i < _labels.size(); ++i) {
        if (i < 9) { 
            _window.draw(_labels[i]);
            _window.draw(_valueTexts[i]);
        }
    }

    const float BAR_MARGIN_LEFT = 140.0f;
    const float BAR_OFFSET = 240.0f;  
    const float BAR_WIDTH = 160.0f;
    const float BAR_HEIGHT = 18.0f;
    const float BAR_ROW_SPACING = 48.0f;
    const float AUDIO_Y = 150.0f;

    drawVolumeBar(BAR_MARGIN_LEFT + BAR_OFFSET, AUDIO_Y - 1, BAR_WIDTH, BAR_HEIGHT, 
                  _masterVolumeLevel / 10.0f);
    drawVolumeBar(BAR_MARGIN_LEFT + BAR_OFFSET, AUDIO_Y + BAR_ROW_SPACING - 1, BAR_WIDTH, BAR_HEIGHT, 
                  _musicVolumeLevel / 10.0f);
    drawVolumeBar(BAR_MARGIN_LEFT + BAR_OFFSET, AUDIO_Y + 2 * BAR_ROW_SPACING - 1, BAR_WIDTH, BAR_HEIGHT, 
                  _sfxVolumeLevel / 10.0f);

    drawNowPlayingWidget();

    for (auto& button : _buttons) {
        button->draw(_window);
    }
}

void SettingsMenu::drawVolumeBar(float x, float y, float width, float height, float volumePercent) {
    
    sf::RectangleShape background(sf::Vector2f(width, height));
    background.setPosition(x, y);
    background.setFillColor(sf::Color(40, 40, 40));
    background.setOutlineColor(sf::Color(100, 100, 100));
    background.setOutlineThickness(1.0f);
    _window.draw(background);

    float fillWidth = width * volumePercent;
    if (fillWidth > 0) {
        sf::RectangleShape fill(sf::Vector2f(fillWidth, height));
        fill.setPosition(x, y);

        if (volumePercent < 0.3f) {
            fill.setFillColor(sf::Color(100, 200, 100)); 
        } else if (volumePercent < 0.7f) {
            fill.setFillColor(sf::Color(200, 200, 100)); 
        } else {
            fill.setFillColor(sf::Color(200, 100, 100)); 
        }
        
        _window.draw(fill);
    }
}

void SettingsMenu::drawNowPlayingWidget() {
    _window.draw(_nowPlayingTitle);
    _window.draw(_nowPlayingTrack);
    _window.draw(_progressBarBackground);
    _window.draw(_progressBarFill);
}

void SettingsMenu::drawSectionBox(float x, float y, float width, float height, const std::string& title, const sf::Color& color) {
    
    sf::RectangleShape box(sf::Vector2f(width, height));
    box.setPosition(x, y);
    box.setFillColor(color);
    box.setOutlineColor(sf::Color(100, 100, 100, 150));
    box.setOutlineThickness(2.0f);
    _window.draw(box);

    sf::Text titleText;
    titleText.setString(title);
    titleText.setFont(_font);
    titleText.setCharacterSize(22);
    titleText.setFillColor(sf::Color(200, 230, 255));
    titleText.setStyle(sf::Text::Bold);
    titleText.setPosition(x + 10.0f, y + 5.0f);
    _window.draw(titleText);
}

void SettingsMenu::onMasterVolumeUpClicked() {
    if (_masterVolumeLevel < 10) {
        _masterVolumeLevel++;
        updateDisplayValues();
        std::cout << "Master volume: " << _masterVolumeLevel << std::endl;
        if (_audioManager) {
            float vol = static_cast<float>(_masterVolumeLevel) * 10.0f;
            _audioManager->setMusicVolume(vol * (_musicVolumeLevel / 10.0f));
            _audioManager->setSoundVolume(vol * (_sfxVolumeLevel / 10.0f));
        }
    }
}

void SettingsMenu::onMasterVolumeDownClicked() {
    if (_masterVolumeLevel > 0) {
        _masterVolumeLevel--;
        updateDisplayValues();
        std::cout << "Master volume: " << _masterVolumeLevel << std::endl;
        if (_audioManager) {
            float vol = static_cast<float>(_masterVolumeLevel) * 10.0f;
            _audioManager->setMusicVolume(vol * (_musicVolumeLevel / 10.0f));
            _audioManager->setSoundVolume(vol * (_sfxVolumeLevel / 10.0f));
        }
    }
}

void SettingsMenu::onMusicVolumeUpClicked() {
    if (_musicVolumeLevel < 10) {
        _musicVolumeLevel++;
        updateDisplayValues();
        std::cout << "Music volume: " << _musicVolumeLevel << std::endl;
        if (_audioManager) {
            float vol = static_cast<float>(_masterVolumeLevel * _musicVolumeLevel);
            _audioManager->setMusicVolume(vol);
        }
    }
}

void SettingsMenu::onMusicVolumeDownClicked() {
    if (_musicVolumeLevel > 0) {
        _musicVolumeLevel--;
        updateDisplayValues();
        std::cout << "Music volume: " << _musicVolumeLevel << std::endl;
        if (_audioManager) {
            float vol = static_cast<float>(_masterVolumeLevel * _musicVolumeLevel);
            _audioManager->setMusicVolume(vol);
        }
    }
}

void SettingsMenu::onSFXVolumeUpClicked() {
    if (_sfxVolumeLevel < 10) {
        _sfxVolumeLevel++;
        updateDisplayValues();
        std::cout << "SFX volume: " << _sfxVolumeLevel << std::endl;
        if (_audioManager) {
            float vol = static_cast<float>(_masterVolumeLevel * _sfxVolumeLevel);
            _audioManager->setSoundVolume(vol);
        }
    }
}

void SettingsMenu::onSFXVolumeDownClicked() {
    if (_sfxVolumeLevel > 0) {
        _sfxVolumeLevel--;
        updateDisplayValues();
        std::cout << "SFX volume: " << _sfxVolumeLevel << std::endl;
        if (_audioManager) {
            float vol = static_cast<float>(_masterVolumeLevel * _sfxVolumeLevel);
            _audioManager->setSoundVolume(vol);
        }
    }
}

void SettingsMenu::onDifficultyClicked() {
    _difficultyLevel = (_difficultyLevel + 1) % 3;
    updateDisplayValues();
    std::cout << "Difficulty: " << _difficultyNames[_difficultyLevel] << std::endl;
}

void SettingsMenu::onControlsClicked() {
    std::cout << "Controls configuration (not implemented yet)" << std::endl;
}

void SettingsMenu::onMenuMusicPrevClicked() {
    if (_musicManager) {
        _musicManager->cyclePreviousContextMusic(MusicContext::MENU);  
        updateDisplayValues();
        std::cout << "Menu music: " << _musicManager->getAssignedTrackTitle(MusicContext::MENU) << std::endl;
    }
}

void SettingsMenu::onMenuMusicNextClicked() {
    if (_musicManager) {
        _musicManager->cycleContextMusic(MusicContext::MENU);  
        updateDisplayValues();
        std::cout << "Menu music: " << _musicManager->getAssignedTrackTitle(MusicContext::MENU) << std::endl;
    }
}

void SettingsMenu::onCombatMusicPrevClicked() {
    if (_musicManager) {
        _musicManager->cyclePreviousContextMusic(MusicContext::COMBAT);  
        updateDisplayValues();
        std::cout << "Combat music: " << _musicManager->getAssignedTrackTitle(MusicContext::COMBAT) << std::endl;
    }
}

void SettingsMenu::onCombatMusicNextClicked() {
    if (_musicManager) {
        _musicManager->cycleContextMusic(MusicContext::COMBAT);  
        updateDisplayValues();
        std::cout << "Combat music: " << _musicManager->getAssignedTrackTitle(MusicContext::COMBAT) << std::endl;
    }
}

void SettingsMenu::onBossMusicPrevClicked() {
    if (_musicManager) {
        _musicManager->cyclePreviousContextMusic(MusicContext::BOSS);  
        updateDisplayValues();
        std::cout << "Boss music: " << _musicManager->getAssignedTrackTitle(MusicContext::BOSS) << std::endl;
    }
}

void SettingsMenu::onBossMusicNextClicked() {
    if (_musicManager) {
        _musicManager->cycleContextMusic(MusicContext::BOSS);  
        updateDisplayValues();
        std::cout << "Boss music: " << _musicManager->getAssignedTrackTitle(MusicContext::BOSS) << std::endl;
    }
}

void SettingsMenu::onShuffleClicked() {
    if (_musicManager) {
        bool newShuffle = !_musicManager->isShuffleCombat();
        _musicManager->setShuffleCombat(newShuffle);
        updateDisplayValues();
        std::cout << "Combat shuffle: " << (newShuffle ? "ON" : "OFF") << std::endl;
    }
}

void SettingsMenu::onBackClicked() {
    std::cout << "Back to main menu" << std::endl;
    _selectedAction = AppState::MAIN_MENU;
}

void SettingsMenu::syncFromAudioManager() {
    if (_audioManager) {
        
        int musicVol = static_cast<int>(_audioManager->getMusicVolume() / 10.0f + 0.5f);
        if (musicVol < 0) musicVol = 0;
        if (musicVol > 10) musicVol = 10;
        _musicVolumeLevel = musicVol;

        int sfxVol = static_cast<int>(_audioManager->getSoundVolume() / 10.0f + 0.5f);
        if (sfxVol < 0) sfxVol = 0;
        if (sfxVol > 10) sfxVol = 10;
        _sfxVolumeLevel = sfxVol;

        _masterVolumeLevel = (_musicVolumeLevel + _sfxVolumeLevel) / 2;
        
        updateDisplayValues();
    }
}

void SettingsMenu::syncFromMusicManager() {
    if (_musicManager) {
        updateDisplayValues();
    }
}

