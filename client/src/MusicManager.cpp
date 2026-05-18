#include "MusicManager.hpp"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <json/json.h>

MusicManager::MusicManager(AudioManager* audioManager)
    : _audioManager(audioManager),
      _currentContext(MusicContext::MENU),
      _isTransitioning(false),
      _transitionTimer(0.0f),
      _fadeOutDuration(FADE_OUT_DURATION),
      _fadeInDuration(FADE_IN_DURATION),
      _shuffleCombat(true),
      _combatPlaylistIndex(0)
{
    _randomGenerator.seed(std::random_device{}());
}

MusicManager::~MusicManager() {
    if (_audioManager) {
        _audioManager->stopMusic();
    }
}

bool MusicManager::loadConfiguration(const std::string& configPath) {
    _configPath = configPath;
    
    std::ifstream file(configPath);
    if (!file.is_open()) {
        std::cerr << "Failed to open music config file: " << configPath << std::endl;
        return false;
    }
    
    Json::Value root;
    Json::CharReaderBuilder builder;
    std::string errors;
    
    if (!Json::parseFromStream(builder, file, &root, &errors)) {
        std::cerr << "JSON parsing error in " << configPath << ": " << errors << std::endl;
        return false;
    }
    
    try {
        
        const Json::Value& tracks = root["tracks"];
        for (const auto& trackValue : tracks) {
            MusicTrack track;
            track.id = trackValue.get("id", "").asString();
            track.title = trackValue.get("title", "").asString();
            track.filepath = trackValue.get("file", "").asString();
            track.defaultVolume = trackValue.get("defaultVolume", 0.5f).asFloat();

            const Json::Value& contexts = trackValue["contexts"];
            for (const auto& ctx : contexts) {
                track.contexts.push_back(stringToContext(ctx.asString()));
            }
            
            _tracks.push_back(track);
            
            std::cout << "Loaded music track: " << track.title << " (" << track.id << ")" << std::endl;
        }
        
        std::cout << "Music configuration loaded: " << _tracks.size() << " tracks" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading music config: " << e.what() << std::endl;
        return false;
    }
}

bool MusicManager::loadUserPreferences(const std::string& prefsPath) {
    _prefsPath = prefsPath;
    
    std::ifstream file(prefsPath);
    if (!file.is_open()) {
        std::cout << "No user music preferences found, using defaults" << std::endl;

        auto menuTracks = getTracksForContext(MusicContext::MENU);
        auto combatTracks = getTracksForContext(MusicContext::COMBAT);
        auto bossTracks = getTracksForContext(MusicContext::BOSS);
        
        if (!menuTracks.empty()) _assignments["menu"] = menuTracks[0];
        if (!combatTracks.empty()) _assignments["combat"] = combatTracks[0];
        if (!bossTracks.empty()) _assignments["boss"] = bossTracks[0];
        
        return true;
    }
    
    Json::Value root;
    Json::CharReaderBuilder builder;
    std::string errors;
    
    if (!Json::parseFromStream(builder, file, &root, &errors)) {
        std::cerr << "JSON parsing error in " << prefsPath << ": " << errors << std::endl;
        return false;
    }
    
    try {
        
        const Json::Value& assignments = root["assignments"];
        for (const auto& key : assignments.getMemberNames()) {
            _assignments[key] = assignments[key].asString();  
        }

        _shuffleCombat = root.get("shuffleCombat", true).asBool();
        
        std::cout << "User music preferences loaded" << std::endl;
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error loading user preferences: " << e.what() << std::endl;
        return false;
    }
}

bool MusicManager::saveUserPreferences(const std::string& prefsPath) {
    Json::Value root;
    root["version"] = "1.0";

    Json::Value assignments;
    for (const auto& [contextStr, trackId] : _assignments) {
        assignments[contextStr] = trackId;  
    }
    root["assignments"] = assignments;

    root["shuffleCombat"] = _shuffleCombat;

    std::ofstream file(prefsPath);
    if (!file.is_open()) {
        std::cerr << "Failed to save user preferences to: " << prefsPath << std::endl;
        return false;
    }
    
    Json::StreamWriterBuilder builder;
    builder["indentation"] = "  ";
    std::unique_ptr<Json::StreamWriter> writer(builder.newStreamWriter());
    writer->write(root, &file);
    
    std::cout << "User music preferences saved" << std::endl;
    return true;
}

void MusicManager::setContext(MusicContext context) {
    if (_currentContext == context) {
        return;
    }
    
    std::cout << "Changing music context from " << contextToString(_currentContext) 
              << " to " << contextToString(context) << std::endl;
    
    _currentContext = context;
    playContextMusic();
}

void MusicManager::playContextMusic() {
    if (!_audioManager) {
        std::cerr << "AudioManager is null" << std::endl;
        return;
    }

    std::string trackId;
    
    switch (_currentContext) {
        case MusicContext::MENU:
        case MusicContext::SETTINGS:
            trackId = getAssignedTrackId(MusicContext::MENU);
            break;
            
        case MusicContext::COMBAT:
            if (_shuffleCombat) {
                selectNextCombatTrack();
                return;
            } else {
                trackId = getAssignedTrackId(MusicContext::COMBAT);
            }
            break;
            
        case MusicContext::BOSS:
            trackId = getAssignedTrackId(MusicContext::BOSS);
            break;
            
        case MusicContext::GAME_OVER:
        case MusicContext::VICTORY:
            
            trackId = getAssignedTrackId(MusicContext::MENU);
            break;
    }
    
    if (!trackId.empty()) {
        transitionToTrack(trackId);
    }
}

void MusicManager::transitionToTrack(const std::string& trackId) {
    if (trackId == _currentTrackId && _audioManager->isMusicPlaying()) {
        return;
    }
    
    const MusicTrack* track = findTrack(trackId);
    if (!track) {
        std::cerr << "Track not found: " << trackId << std::endl;
        return;
    }
    
    std::cout << "Transitioning to track: " << track->title << std::endl;

    _audioManager->stopMusic();

    if (_audioManager->loadMusic(track->filepath)) {
        _audioManager->playMusic(true);
        _currentTrackId = trackId;
        std::cout << "Now playing: " << track->title << std::endl;
    }
}

void MusicManager::selectNextCombatTrack() {
    auto combatTracks = getCombatPlaylist();
    
    if (combatTracks.empty()) {
        std::cerr << "No combat tracks available" << std::endl;
        return;
    }

    if (_shuffleCombat) {
        std::uniform_int_distribution<size_t> dist(0, combatTracks.size() - 1);
        _combatPlaylistIndex = dist(_randomGenerator);
    } else {
        _combatPlaylistIndex = (_combatPlaylistIndex + 1) % combatTracks.size();
    }
    
    transitionToTrack(combatTracks[_combatPlaylistIndex]);
}

void MusicManager::nextTrack() {
    if (_currentContext == MusicContext::COMBAT) {
        selectNextCombatTrack();
    } else {
        
        cycleContextMusic(_currentContext);
    }
}

void MusicManager::previousTrack() {
    
    nextTrack();
}

void MusicManager::stopMusic() {
    if (_audioManager) {
        _audioManager->stopMusic();
    }
}

void MusicManager::pauseMusic() {
    if (_audioManager) {
        _audioManager->pauseMusic();
    }
}

void MusicManager::resumeMusic() {
    if (_audioManager) {
        _audioManager->playMusic(true);
    }
}

void MusicManager::update(float deltaTime) {
    
    if (_currentContext == MusicContext::COMBAT && _shuffleCombat) {
        if (!_audioManager->isMusicPlaying()) {
            selectNextCombatTrack();
        }
    }
}

void MusicManager::assignTrackToContext(const std::string& trackId, MusicContext context) {
    const MusicTrack* track = findTrack(trackId);
    if (!track) {
        std::cerr << "Cannot assign unknown track: " << trackId << std::endl;
        return;
    }
    
    _assignments[contextToString(context)] = trackId;  
    std::cout << "Assigned " << track->title << " to " << contextToString(context) << std::endl;

    saveUserPreferences(_prefsPath);
}

void MusicManager::cycleContextMusic(MusicContext context) {
    auto tracks = getTracksForContext(context);
    
    if (tracks.empty()) {
        std::cerr << "No tracks available for context: " << contextToString(context) << std::endl;
        return;
    }

    std::string currentId = getAssignedTrackId(context);
    auto it = std::find(tracks.begin(), tracks.end(), currentId);

    size_t currentIndex = (it != tracks.end()) ? (it - tracks.begin()) : 0;
    size_t nextIndex = (currentIndex + 1) % tracks.size();
    
    std::string nextTrackId = tracks[nextIndex];
    assignTrackToContext(nextTrackId, context);

    if (_currentContext == context) {
        transitionToTrack(nextTrackId);
    }
}

void MusicManager::cyclePreviousContextMusic(MusicContext context) {
    auto tracks = getTracksForContext(context);
    
    if (tracks.empty()) {
        std::cerr << "No tracks available for context: " << contextToString(context) << std::endl;
        return;
    }

    std::string currentId = getAssignedTrackId(context);
    auto it = std::find(tracks.begin(), tracks.end(), currentId);

    size_t currentIndex = (it != tracks.end()) ? (it - tracks.begin()) : 0;
    size_t prevIndex = (currentIndex == 0) ? (tracks.size() - 1) : (currentIndex - 1);
    
    std::string prevTrackId = tracks[prevIndex];
    assignTrackToContext(prevTrackId, context);

    if (_currentContext == context) {
        transitionToTrack(prevTrackId);
    }
}

std::string MusicManager::getAssignedTrackTitle(MusicContext context) const {
    std::string trackId = getAssignedTrackId(context);
    const MusicTrack* track = findTrack(trackId);
    return track ? track->title : "None";
}

std::string MusicManager::getAssignedTrackId(MusicContext context) const {
    
    std::string contextStr = contextToString(context);
    auto it = _assignments.find(contextStr);
    if (it != _assignments.end()) {
        return it->second;  
    }

    for (const auto& track : _tracks) {
        for (const auto& ctx : track.contexts) {
            if (ctx == context) {
                return track.id;
            }
        }
    }
    return "";
}

std::vector<std::string> MusicManager::getTracksForContext(MusicContext context) const {
    std::vector<std::string> result;
    
    for (const auto& track : _tracks) {
        for (const auto& ctx : track.contexts) {
            if (ctx == context) {
                result.push_back(track.id);
                break;
            }
        }
    }
    
    return result;
}

std::vector<std::string> MusicManager::getCombatPlaylist() const {
    return getTracksForContext(MusicContext::COMBAT);
}

void MusicManager::setShuffleCombat(bool shuffle) {
    _shuffleCombat = shuffle;
    std::cout << "Combat shuffle: " << (shuffle ? "ON" : "OFF") << std::endl;
    saveUserPreferences(_prefsPath);
}

void MusicManager::setMusicVolume(float volume) {
    if (_audioManager) {
        _audioManager->setMusicVolume(volume);
    }
}

float MusicManager::getMusicVolume() const {
    return _audioManager ? _audioManager->getMusicVolume() : 0.0f;
}

const MusicTrack* MusicManager::findTrack(const std::string& trackId) const {
    for (const auto& track : _tracks) {
        if (track.id == trackId) {
            return &track;
        }
    }
    return nullptr;
}

std::string MusicManager::contextToString(MusicContext context) {
    switch (context) {
        case MusicContext::MENU: return "menu";
        case MusicContext::SETTINGS: return "settings";
        case MusicContext::COMBAT: return "combat";
        case MusicContext::BOSS: return "boss";
        case MusicContext::GAME_OVER: return "game_over";
        case MusicContext::VICTORY: return "victory";
        default: return "unknown";
    }
}

MusicContext MusicManager::stringToContext(const std::string& str) {
    if (str == "menu") return MusicContext::MENU;
    if (str == "settings") return MusicContext::SETTINGS;
    if (str == "combat") return MusicContext::COMBAT;
    if (str == "boss") return MusicContext::BOSS;
    if (str == "game_over") return MusicContext::GAME_OVER;
    if (str == "victory") return MusicContext::VICTORY;
    return MusicContext::MENU;
}

