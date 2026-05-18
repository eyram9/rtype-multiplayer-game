#pragma once

#include "../core/Registry.hpp"
#include "../components/Sprite.hpp"
#include "../components/Transform.hpp"
#include <SFML/Graphics.hpp>

namespace ecs {

class RenderSystem {
public:
    RenderSystem(sf::RenderWindow* window = nullptr);
    ~RenderSystem() = default;
    
    void update(Registry& registry, float deltaTime);
    void render(Registry& registry);
    void initialize(Registry& registry);
    
    void setRenderWindow(sf::RenderWindow* window) { _window = window; }

private:
    sf::RenderWindow* _window;
};

} 