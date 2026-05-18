#include "../../include/ecs/systems/RenderSystem.hpp"
#include "../../include/ecs/components/Transform.hpp"
#include "../../include/ecs/components/Sprite.hpp"
#include <iostream>

namespace ecs {

RenderSystem::RenderSystem(sf::RenderWindow* window) : _window(window) {}

void RenderSystem::update(Registry& registry, float deltaTime) {
    if (!_window) return;

    registry.forEach<Sprite>([&](EntityId id, auto components) {
        auto [sprite] = components;
        if (sprite) {
            sprite->updateAnimation(deltaTime);
        }
    });
}

void RenderSystem::render(Registry& registry) {
    if (!_window) return;

    registry.forEach<Transform, Sprite>([&](EntityId id, auto components) {
        auto [transform, sprite] = components;
        if (transform && sprite && sprite->active) {
            
            sprite->setPosition(transform->x, transform->y);

            sprite->setScale(transform->scaleX, transform->scaleY);

            _window->draw(sprite->sprite);
        }
    });
}

void RenderSystem::initialize(Registry& registry) {
    std::cout << "RenderSystem initialized" << std::endl;
}

} 