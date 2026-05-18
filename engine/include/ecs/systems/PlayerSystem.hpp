#pragma once

#include "../core/System.hpp"
#include "../core/Registry.hpp"
#include "../components/Player.hpp"
#include "../components/Transform.hpp"
#include "../components/Velocity.hpp"
#include "../components/Sprite.hpp"
#include <SFML/Window/Keyboard.hpp>

namespace ecs {

class PlayerSystem : public System<PlayerSystem> {
public:
    PlayerSystem() = default;
    ~PlayerSystem() = default;

    void update(Registry& registry, float deltaTime) override;

    int getPriority() const override { return 10; } 

private:
    
    void handleInput(Player& player);

    void applyMovement(const Player& player, Velocity& velocity, float deltaTime);

    void constrainToBounds(const Player& player, Transform& transform, const Sprite& sprite);
};

} 