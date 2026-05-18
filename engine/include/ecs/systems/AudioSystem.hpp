#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/Audio.hpp"
#include <memory>

class AudioManager;

namespace ecs {

class AudioSystem : public System<AudioSystem> {
public:
    AudioSystem();
    ~AudioSystem() = default;

    void initialize(Registry& registry) override;

    void update(Registry& registry, float deltaTime) override;

    void setAudioManager(AudioManager* audioManager);

    int getPriority() const override { return 40; } 

    void setVolumeSettings(float masterVolume, float musicVolume, float sfxVolume);

    void playSound(const std::string& soundName, float volume = 1.0f);

    void playMusic(const std::string& musicName, bool loop = true, float volume = 0.5f);

    void stopAll();

private:
    
    void processAudioEvents(Registry& registry, float deltaTime);

    void updateAudioTimers(Registry& registry, float deltaTime);

    void handleAudioEvent(Audio& audio);

    float calculateEffectiveVolume(const Audio& audio) const;

    void createBulletAudio(Registry& registry, EntityId entity, bool isSpecialBullet = false);

    void createExplosionAudio(Registry& registry, EntityId entity);

private:
    
    AudioManager* _audioManager;
    
    float _masterVolume;
    float _musicVolume;
    float _sfxVolume;
    
    bool _initialized;
    
    std::string _currentMusic;
    bool _musicPlaying;
    
    static constexpr float DEFAULT_SFX_VOLUME = 0.75f;
    static constexpr float DEFAULT_MUSIC_VOLUME = 0.5f;
    static constexpr float DEFAULT_MASTER_VOLUME = 1.0f;
};

} 