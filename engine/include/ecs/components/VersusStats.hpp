#pragma once
#include <cstdint>
#include <string>
#include <map>

namespace ecs {

struct VersusStats {
    float remainingTime {60.0f};
    float totalTime {60.0f};
    bool gameEnded {false};
    
    std::map<int, int> playerKills;
    std::map<int, std::string> playerNames;
    
    int winnerId {-1};
    int winnerKills {0};
    bool isDraw {false};
    
    VersusStats() = default;
    
    void addKill(int playerId) {
        playerKills[playerId]++;
    }
    
    int getKills(int playerId) const {
        auto it = playerKills.find(playerId);
        return (it != playerKills.end()) ? it->second : 0;
    }
    
    void registerPlayer(int playerId, const std::string& name = "") {
        playerKills[playerId] = 0;
        playerNames[playerId] = name.empty() ? ("Player " + std::to_string(playerId)) : name;
    }
    
    void updateTimer(float deltaTime) {
        if (!gameEnded && remainingTime > 0.0f) {
            remainingTime -= deltaTime;
            if (remainingTime <= 0.0f) {
                remainingTime = 0.0f;
                gameEnded = true;
                determineWinner();
            }
        }
    }
    
    void determineWinner() {
        winnerId = -1;
        winnerKills = -1;
        isDraw = false;
        
        std::vector<int> topPlayers;
        
        for (const auto& [playerId, kills] : playerKills) {
            if (kills > winnerKills) {
                winnerKills = kills;
                topPlayers.clear();
                topPlayers.push_back(playerId);
            } else if (kills == winnerKills) {
                topPlayers.push_back(playerId);
            }
        }
        
        if (topPlayers.size() > 1) {
            isDraw = true;
        } else if (!topPlayers.empty()) {
            winnerId = topPlayers[0];
        }
    }
    
    std::string getWinnerName() const {
        if (isDraw) return "DRAW";
        auto it = playerNames.find(winnerId);
        return (it != playerNames.end()) ? it->second : "Unknown";
    }
    
    float getProgress() const {
        return 1.0f - (remainingTime / totalTime);
    }
    
    int getMinutes() const {
        return static_cast<int>(remainingTime) / 60;
    }
    
    int getSeconds() const {
        return static_cast<int>(remainingTime) % 60;
    }
};

}

