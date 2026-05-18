#pragma once
#include <SFML/Audio.hpp>
#include <memory>
#include <unordered_map>
#include <string>
#include <list>

class AudioManager {
public:
    AudioManager();
    ~AudioManager();

    bool loadMusic(const std::string& filepath);
    bool loadSound(const std::string& name, const std::string& filepath);
    
    void playMusic(bool loop = true);
    void stopMusic();
    void pauseMusic();
    void playSound(const std::string& name);
    
    void setMusicVolume(float volume);
    void setSoundVolume(float volume);
    float getMusicVolume() const;
    float getSoundVolume() const;
    
    bool isMusicPlaying() const;

    float getMusicProgress() const;  
    float getMusicPlayingOffset() const;  
    float getMusicDuration() const;  

private:
    static const size_t MAX_SOUNDS = 16;
    
    sf::Music _music;
    std::unordered_map<std::string, sf::SoundBuffer> _soundBuffers;
    std::list<sf::Sound> _sounds;
    
    float _musicVolume;
    float _soundVolume;
};