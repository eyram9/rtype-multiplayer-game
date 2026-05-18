#include "LevelEditor.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    
    sf::RenderWindow window(sf::VideoMode(1024, 768), "R-Type Level Editor");
    window.setFramerateLimit(60);

    SimpleLevelEditor editor(window);

    sf::Clock clock;
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            
            editor.handleEvent(event);
        }
        
        float deltaTime = clock.restart().asSeconds();
        editor.update(deltaTime);
        
        window.clear();
        editor.render();
        window.display();
    }
    
    return 0;
}

