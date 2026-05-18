#include "AudioManager.hpp"
#include <iostream>

AudioManager::AudioManager() : _musicVolume(50.0f), _soundVolume(75.0f) {
}

AudioManager::~AudioManager() {
    stopMusic();
}

bool AudioManager::loadMusic(const std::string& filepath) {
    if (!_music.openFromFile(filepath)) {
        std::cerr << "Failed to load music: " << filepath << std::endl;
        return false;
    }
    
    _music.setVolume(_musicVolume);
    std::cout << "Loaded music: " << filepath << std::endl;
    return true;
}

bool AudioManager::loadSound(const std::string& name, const std::string& filepath) {
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile(filepath)) {
        std::cerr << "Failed to load sound: " << filepath << std::endl;
        return false;
    }
    
    _soundBuffers[name] = buffer;
    std::cout << "Loaded sound: " << name << " from " << filepath << std::endl;
    return true;
}

void AudioManager::playMusic(bool loop) {
    _music.setLoop(loop);
    _music.play();
}

void AudioManager::stopMusic() {
    _music.stop();
}

void AudioManager::pauseMusic() {
    _music.pause();
}

void AudioManager::playSound(const std::string& name) {
    auto it = _soundBuffers.find(name);
    if (it != _soundBuffers.end()) {
        
        sf::Sound* sound = nullptr;
        for (auto& s : _sounds) {
            if (s.getStatus() == sf::Sound::Stopped) {
                sound = &s;
                break;
            }
        }
        
        if (!sound && _sounds.size() < MAX_SOUNDS) {
            _sounds.emplace_back();
            sound = &_sounds.back();
        } else if (!sound) {
            sound = &_sounds.front(); 
        }
        
        if (sound) {
            sound->setBuffer(it->second);
            sound->setVolume(_soundVolume);
            sound->play();
        }
    } else {
        std::cerr << "Sound not found: " << name << std::endl;
    }
}

void AudioManager::setMusicVolume(float volume) {
    _musicVolume = std::max(0.0f, std::min(100.0f, volume));
    _music.setVolume(_musicVolume);
}

void AudioManager::setSoundVolume(float volume) {
    _soundVolume = std::max(0.0f, std::min(100.0f, volume));
    
    for (auto& sound : _sounds) {
        sound.setVolume(_soundVolume);
    }
}

float AudioManager::getMusicVolume() const {
    return _musicVolume;
}

float AudioManager::getSoundVolume() const {
    return _soundVolume;
}

bool AudioManager::isMusicPlaying() const {
    return _music.getStatus() == sf::Music::Playing;
}

float AudioManager::getMusicProgress() const {
    if (_music.getStatus() == sf::Music::Stopped) {
        return 0.0f;
    }
    
    sf::Time duration = _music.getDuration();
    sf::Time offset = _music.getPlayingOffset();
    
    if (duration.asSeconds() > 0.0f) {
        return offset.asSeconds() / duration.asSeconds();
    }
    
    return 0.0f;
}

float AudioManager::getMusicPlayingOffset() const {
    return _music.getPlayingOffset().asSeconds();
}

float AudioManager::getMusicDuration() const {
    return _music.getDuration().asSeconds();
}