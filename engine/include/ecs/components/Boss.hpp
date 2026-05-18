#pragma once

#include <string>
#include <vector>
#include <SFML/System/Vector2.hpp>

namespace ecs {

enum class BossType {
    DOBKERATOPS,    
    BIG_SHIP,       
    HIVE_QUEEN      
};

enum class BossPhase {
    PHASE_1,        
    PHASE_2,        
    PHASE_3         
};

enum class AttackPattern {
    NONE,
    MISSILE_BARRAGE,    
    LASER_SWEEP,        
    RAM_ATTACK,         
    SPAWN_SUPPORTERS,   
    LASER_BEAM,         
    ACID_SPREAD,        
    FINAL_RAGE          
};

struct Boss {
    BossType type {BossType::DOBKERATOPS};
    BossPhase currentPhase {BossPhase::PHASE_1};
    float maxHealth {20.0f};
    float currentHealthPercent {1.0f}; 

    AttackPattern currentAttack {AttackPattern::NONE};
    float attackTimer {0.0f};
    float attackCooldown {0.0f};
    float patternDuration {0.0f};

    int missilesRemaining {0};
    float missileSpawnInterval {0.1f};
    float lastMissileSpawn {0.0f};

    float laserAngle {0.0f};
    float laserSpeed {90.0f}; 
    bool laserSweepingLeft {true};

    sf::Vector2f ramTarget {0.0f, 0.0f};
    float ramSpeed {200.0f};
    bool isRamming {false};
    float ramDuration {2.0f};

    bool phaseChanged {false};

    float movementTimer {0.0f};
    sf::Vector2f basePosition {700.0f, 284.0f}; 

    std::vector<AttackPattern> phase1Attacks;
    std::vector<AttackPattern> phase2Attacks;
    std::vector<AttackPattern> phase3Attacks;
    
    Boss(BossType bossType = BossType::DOBKERATOPS, float health = 20.0f)
        : type(bossType), maxHealth(health), currentHealthPercent(1.0f) {
        initializeAttackPatterns();
    }
    
    void initializeAttackPatterns() {
        
        phase1Attacks = {AttackPattern::MISSILE_BARRAGE, AttackPattern::LASER_SWEEP};
        phase2Attacks = {AttackPattern::MISSILE_BARRAGE, AttackPattern::RAM_ATTACK, AttackPattern::LASER_SWEEP};
        phase3Attacks = {AttackPattern::RAM_ATTACK, AttackPattern::MISSILE_BARRAGE, AttackPattern::LASER_SWEEP, AttackPattern::FINAL_RAGE};
    }
    
    void updateHealthPercent(float currentHP, float maxHP) {
        currentHealthPercent = currentHP / maxHP;

        BossPhase newPhase = BossPhase::PHASE_1;
        if (currentHealthPercent <= 0.33f) {
            newPhase = BossPhase::PHASE_3;
        } else if (currentHealthPercent <= 0.66f) {
            newPhase = BossPhase::PHASE_2;
        }
        
        if (newPhase != currentPhase) {
            phaseChanged = true;
            currentPhase = newPhase;
        } else {
            phaseChanged = false;
        }
    }
    
    AttackPattern getNextAttackPattern() const {
        std::vector<AttackPattern> availableAttacks;
        
        switch (currentPhase) {
            case BossPhase::PHASE_1:
                availableAttacks = phase1Attacks;
                break;
            case BossPhase::PHASE_2:
                availableAttacks = phase2Attacks;
                break;
            case BossPhase::PHASE_3:
                availableAttacks = phase3Attacks;
                break;
        }
        
        if (availableAttacks.empty()) {
            return AttackPattern::MISSILE_BARRAGE; 
        }

        int index = rand() % availableAttacks.size();
        return availableAttacks[index];
    }
    
    void startAttack(AttackPattern pattern) {
        currentAttack = pattern;
        attackTimer = 0.0f;

        float cooldownMultiplier = 1.0f;
        switch (currentPhase) {
            case BossPhase::PHASE_1:
                cooldownMultiplier = 1.0f; 
                break;
            case BossPhase::PHASE_2:
                cooldownMultiplier = 0.7f; 
                break;
            case BossPhase::PHASE_3:
                cooldownMultiplier = 0.4f; 
                break;
        }
        
        switch (pattern) {
            case AttackPattern::MISSILE_BARRAGE:
                missilesRemaining = (currentPhase == BossPhase::PHASE_3) ? 12 : 8; 
                missileSpawnInterval = 0.15f * cooldownMultiplier; 
                patternDuration = 2.0f * cooldownMultiplier;
                break;
            case AttackPattern::LASER_SWEEP:
                laserAngle = laserSweepingLeft ? 180.0f : 0.0f;
                laserSpeed = (currentPhase == BossPhase::PHASE_3) ? 150.0f : 90.0f; 
                patternDuration = 3.0f * cooldownMultiplier;
                break;
            case AttackPattern::RAM_ATTACK:
                isRamming = false;
                ramSpeed = (currentPhase == BossPhase::PHASE_3) ? 300.0f : 200.0f; 
                ramDuration = 2.0f * cooldownMultiplier;
                patternDuration = ramDuration + (1.0f * cooldownMultiplier);
                break;
            default:
                patternDuration = 2.0f * cooldownMultiplier;
                break;
        }
        
        attackCooldown = patternDuration * cooldownMultiplier; 
    }
    
    bool isAttackComplete() const {
        return attackTimer >= patternDuration;
    }
};

}

