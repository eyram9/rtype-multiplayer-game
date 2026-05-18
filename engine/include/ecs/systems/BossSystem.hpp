#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/Boss.hpp"
#include "../components/Transform.hpp"
#include "../components/Health.hpp"
#include "../components/Velocity.hpp"
#include "../components/Bullet.hpp"
#include <SFML/System/Vector2.hpp>

namespace ecs {

class BossSystem : public System<BossSystem> {
public:
    BossSystem();
    ~BossSystem() = default;

    void initialize(Registry& registry) override;
    void update(Registry& registry, float deltaTime) override;

    int getPriority() const override { return 30; }

private:
    void updateBoss(Registry& registry, EntityId bossId, Boss& boss, 
                    Transform& transform, Health& health, Velocity& velocity, 
                    float deltaTime);
    
    void updateAttackPattern(Registry& registry, EntityId bossId, Boss& boss,
                            Transform& transform, float deltaTime);

    void executeMissileBarrage(Registry& registry, EntityId bossId, Boss& boss,
                              Transform& transform, float deltaTime);
    
    void executeLaserSweep(Registry& registry, EntityId bossId, Boss& boss,
                          Transform& transform, sf::Vector2f playerPos, float deltaTime);
    
    void executeRamAttack(Registry& registry, EntityId bossId, Boss& boss,
                          Transform& transform, sf::Vector2f playerPos, float deltaTime);
    
    void spawnBossBullet(Registry& registry, const Transform& bossTransform,
                        const sf::Vector2f& direction, float speed, int damage = 2);

    sf::Vector2f findPlayerPosition(Registry& registry);
};

}

