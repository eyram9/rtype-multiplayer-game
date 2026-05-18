#pragma once

#include <string>

class AudioManager;

namespace ecs {

enum class AudioEventType {
    PLAY_ONCE,      
    PLAY_LOOPED,    
    STOP,           
    PAUSE,          
    RESUME          
};

struct Audio {
    
    std::string soundName;              
    AudioEventType eventType {AudioEventType::PLAY_ONCE};
    
    bool shouldPlay {false};            
    bool loop {false};                  
    float volume {1.0f};                
    
    AudioManager* audioManager {nullptr}; 
    
    bool isPlaying {false};             
    float playbackTimer {0.0f};         
    float maxPlaybackTime {-1.0f};      
    
    bool isMusicTrack {false};          
    bool isUISound {false};             
    bool isGameplaySound {true};        
    
    bool playOnCreate {false};          
    bool playOnDestroy {false};         
    bool playOnCollision {false};       
    
    Audio(const std::string& sound = "", AudioManager* manager = nullptr, 
          float soundVolume = 1.0f, bool shouldLoop = false)
        : soundName(sound), audioManager(manager), volume(soundVolume), loop(shouldLoop) {}
    
    void setSound(const std::string& sound, bool playLoop = false, float playVolume = 1.0f) {
        soundName = sound;
        loop = playLoop;
        volume = playVolume;
        shouldPlay = true;
        eventType = playLoop ? AudioEventType::PLAY_LOOPED : AudioEventType::PLAY_ONCE;
    }
    
    void play() {
        shouldPlay = true;
        eventType = loop ? AudioEventType::PLAY_LOOPED : AudioEventType::PLAY_ONCE;
    }
    
    void stop() {
        shouldPlay = true;
        eventType = AudioEventType::STOP;
        isPlaying = false;
    }
    
    void pause() {
        shouldPlay = true;
        eventType = AudioEventType::PAUSE;
    }
    
    void resume() {
        shouldPlay = true;
        eventType = AudioEventType::RESUME;
    }
    
    void setAudioManager(AudioManager* manager) {
        audioManager = manager;
    }
    
    bool hasAudioManager() const {
        return audioManager != nullptr;
    }
    
    bool updateTimer(float deltaTime) {
        if (isPlaying && maxPlaybackTime > 0.0f) {
            playbackTimer += deltaTime;
            if (playbackTimer >= maxPlaybackTime) {
                isPlaying = false;
                return false;
            }
        }
        return true;
    }
    
    void setMaxPlaybackTime(float maxTime) {
        maxPlaybackTime = maxTime;
        playbackTimer = 0.0f;
    }
    
    void reset() {
        shouldPlay = false;
        isPlaying = false;
        playbackTimer = 0.0f;
    }
    
    void markProcessed() {
        shouldPlay = false;
        if (eventType == AudioEventType::PLAY_ONCE || eventType == AudioEventType::PLAY_LOOPED) {
            isPlaying = true;
            playbackTimer = 0.0f;
        }
    }
    
    void configureBulletSound(bool isSpecialBullet = false) {
        if (isSpecialBullet) {
            soundName = "special_bullet_shot";
        } else {
            soundName = "bullet_shot";
        }
        loop = false;
        volume = 0.7f;
        isGameplaySound = true;
        playOnCreate = true;
    }
    
    void configureExplosionSound() {
        soundName = "explosion";
        loop = false;
        volume = 0.8f;
        isGameplaySound = true;
        playOnCreate = true;
    }
    
    void configureBackgroundMusic(const std::string& musicName) {
        soundName = musicName;
        loop = true;
        volume = 0.5f;
        isMusicTrack = true;
        isGameplaySound = false;
    }
    
    bool isSoundEffect() const {
        return !isMusicTrack;
    }
    
    float getEffectiveVolume(float masterVolume, float musicVolume, float sfxVolume) const {
        float baseVolume = volume;
        if (isMusicTrack) {
            return baseVolume * musicVolume * masterVolume;
        } else {
            return baseVolume * sfxVolume * masterVolume;
        }
    }
};

} 