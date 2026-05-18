#pragma once
#include "../core/Registry.hpp"
#include "../components/VersusStats.hpp"
#include "../components/Enemy.hpp"
#include "../components/Health.hpp"
#include "../components/Bullet.hpp"
#include <iostream>

namespace ecs {

class VersusSystem {
public:
    VersusSystem() = default;
    
    void update(Registry& registry, float deltaTime) {
        EntityId statsEntity = 0;
        VersusStats* stats = nullptr;
        
        registry.forEach<VersusStats>([&](EntityId id, auto components) {
            auto [versusStats] = components;
            if (versusStats) {
                statsEntity = id;
                stats = versusStats;
            }
        });
        
        if (!stats) return;
        
        stats->updateTimer(deltaTime);
    }
    
    void registerKill(Registry& registry, int playerId) {
        registry.forEach<VersusStats>([&](EntityId id, auto components) {
            auto [stats] = components;
            if (stats) {
                stats->addKill(playerId);
            }
        });
    }
    
    EntityId createVersusGame(Registry& registry, float duration = 60.0f) {
        EntityId entity = registry.createEntity();
        
        VersusStats stats;
        stats.totalTime = duration;
        stats.remainingTime = duration;
        stats.gameEnded = false;
        
        registry.addComponent(entity, std::move(stats));
        
        return entity;
    }
    
    void registerPlayer(Registry& registry, int playerId, const std::string& name = "") {
        registry.forEach<VersusStats>([&](EntityId id, auto components) {
            auto [stats] = components;
            if (stats) {
                stats->registerPlayer(playerId, name);
            }
        });
    }
    
    bool isGameEnded(Registry& registry) const {
        bool ended = false;
        registry.forEach<VersusStats>([&](EntityId id, auto components) {
            auto [stats] = components;
            if (stats && stats->gameEnded) {
                ended = true;
            }
        });
        return ended;
    }
    
    std::pair<int, int> getWinner(Registry& registry) const {
        std::pair<int, int> result = {-1, 0};
        
        registry.forEach<VersusStats>([&](EntityId id, auto components) {
            auto [stats] = components;
            if (stats && stats->gameEnded) {
                result = {stats->winnerId, stats->winnerKills};
            }
        });
        
        return result;
    }
};

}

