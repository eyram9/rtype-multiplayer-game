#pragma once

#include "AudioManager.hpp"
#include "GameState.hpp"
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <random>

enum class MusicContext {
    MENU,
    SETTINGS,
    COMBAT,
    BOSS,
    GAME_OVER,
    VICTORY
};

struct MusicTrack {
    std::string id;
    std::string title;
    std::string filepath;
    std::vector<MusicContext> contexts;
    float defaultVolume;
    
    MusicTrack() : defaultVolume(0.5f) {}
};

class MusicManager {
public:
    MusicManager(AudioManager* audioManager);
    ~MusicManager();

    bool loadConfiguration(const std::string& configPath);
    bool loadUserPreferences(const std::string& prefsPath);
    bool saveUserPreferences(const std::string& prefsPath);

    void setContext(MusicContext context);
    MusicContext getCurrentContext() const { return _currentContext; }

    void update(float deltaTime);
    void playContextMusic();
    void nextTrack();
    void previousTrack();
    void stopMusic();
    void pauseMusic();
    void resumeMusic();

    void assignTrackToContext(const std::string& trackId, MusicContext context);
    void cycleContextMusic(MusicContext context);
    void cyclePreviousContextMusic(MusicContext context);  
    std::string getAssignedTrackTitle(MusicContext context) const;
    std::string getAssignedTrackId(MusicContext context) const;
    
    void setShuffleCombat(bool shuffle);
    bool isShuffleCombat() const { return _shuffleCombat; }

    std::vector<std::string> getTracksForContext(MusicContext context) const;
    std::vector<MusicTrack> getAllTracks() const { return _tracks; }

    void setMusicVolume(float volume);
    float getMusicVolume() const;

    AudioManager* getAudioManager() const { return _audioManager; }

    static std::string contextToString(MusicContext context);
    static MusicContext stringToContext(const std::string& str);

private:
    void transitionToTrack(const std::string& trackId);
    void selectNextCombatTrack();
    const MusicTrack* findTrack(const std::string& trackId) const;
    std::vector<std::string> getCombatPlaylist() const;
    
private:
    AudioManager* _audioManager;

    std::vector<MusicTrack> _tracks;
    std::unordered_map<std::string, std::string> _assignments;  

    MusicContext _currentContext;
    std::string _currentTrackId;
    bool _isTransitioning;
    float _transitionTimer;
    float _fadeOutDuration;
    float _fadeInDuration;

    bool _shuffleCombat;
    std::vector<std::string> _combatPlaylist;
    size_t _combatPlaylistIndex;

    std::mt19937 _randomGenerator;

    std::string _configPath;
    std::string _prefsPath;
    
    static constexpr float FADE_OUT_DURATION = 1.5f;
    static constexpr float FADE_IN_DURATION = 1.5f;
    static constexpr float TRANSITION_GAP = 0.2f;
};

