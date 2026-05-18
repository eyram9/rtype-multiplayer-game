# R-Type Game Engine Documentation

## Table of Contents

1. [Engine Overview](#engine-overview)
2. [Technical & Comparative Study](#technical--comparative-study)
3. [Engine API Documentation](#engine-api-documentation)
4. [Tooling & Extensibility](#tooling--extensibility)
5. [Demo Implementation](#demo-implementation)

---

## Engine Overview

### Architecture

The R-Type engine is a modern C++ game engine built around the **Entity-Component-System (ECS)** pattern. It provides a flexible foundation for 2D games with networking capabilities and modular design.

```
┌─────────────────────────────────────────────────────────┐
│                    R-Type Engine                        │
├─────────────────────────────────────────────────────────┤
│  Client App          │         Server App               │
│  ┌─────────────┐    │         ┌─────────────────┐      │
│  │ Game Client │    │         │   Game Server   │      │
│  │ - UI/Menus  │    │         │   - Networking  │      │
│  │ - Rendering │    │         │   - Game Logic  │      │
│  └─────────────┘    │         └─────────────────┘      │
├─────────────────────────────────────────────────────────┤
│                    Engine Core                          │
│  ┌─────────────────────────────────────────────────────┐ │
│  │                ECS Registry                         │ │
│  │ Entities │ Components │ Systems                     │ │
│  └─────────────────────────────────────────────────────┘ │
├─────────────────────────────────────────────────────────┤
│ Rendering │ Networking │ Animation │ Resource Mgmt     │
└─────────────────────────────────────────────────────────┘
```

### Core Subsystems

#### ECS (Entity-Component-System)
- **Registry**: Central manager coordinating entities, components, and systems
- **Components**: Pure data structures (Transform, Velocity, Health, Animation)
- **Systems**: Logic processors operating on component combinations
- **Entities**: Unique identifiers linking components together

#### Rendering Subsystem
- **SFML Integration**: Hardware-accelerated 2D graphics with sprite support
- **Animation System**: Frame-based animation with configurable timing and looping
- **Deferred Rendering**: Safe entity destruction preventing iterator invalidation

#### Networking Subsystem
- **UDP Protocol**: Low-latency client-server communication for real-time gameplay
- **Message System**: Structured data exchange for movement, actions, and game state
- **State Synchronization**: Server-authoritative architecture with client prediction

#### Game Logic
- **Collision Detection**: AABB and circular collision algorithms
- **Input Processing**: Configurable keyboard input handling
- **Resource Management**: Template-based caching system for textures and assets

### System Interactions

The engine follows a predictable update cycle:

1. **Input Processing** → Read player inputs
2. **Game Logic** → Process movement, shooting, AI
3. **Physics** → Apply velocities, detect collisions
4. **Animation** → Update sprite frames
5. **Cleanup** → Safely destroy marked entities
6. **Rendering** → Draw all visible entities (separate from logic)

---

## Technical & Comparative Study

### Design Pattern Justifications

#### ECS vs Object-Oriented Hierarchy

**Traditional OOP Problems:**
- Rigid inheritance hierarchies
- Diamond problem with multiple inheritance
- Tight coupling between data and behavior
- Difficult runtime composition

**ECS Benefits:**
- **Composition over Inheritance**: Flexible entity creation by combining components
- **Data-Oriented Design**: Better cache performance through component locality
- **System Isolation**: Easy testing and debugging of individual systems
- **Runtime Flexibility**: Add/remove behaviors dynamically

```cpp
// ECS approach - flexible composition
auto playerId = registry.createEntity();
registry.addComponent<Transform>(playerId, {x, y, w, h});
registry.addComponent<Velocity>(playerId, {vx, vy});
registry.addComponent<Health>(playerId, {100, 100, true});
// Easy to add new behaviors without changing existing code
```

#### Template-Based Component Storage

The engine uses template specialization for type-safe, efficient component storage:

```cpp
template <typename T>
class ComponentStorage : public IComponentStorage {
    std::unordered_map<EntityId, T> _components;
public:
    T* get(EntityId id) { /* O(1) type-safe access */ }
};
```

**Advantages:**
- **Type Safety**: Compile-time type checking prevents runtime errors
- **Performance**: No virtual function calls for component access
- **Memory Efficiency**: Contiguous storage per component type improves cache performance

### Library Choices

#### SFML vs Alternatives

| Library | Pros | Cons | Best For |
|---------|------|------|----------|
| **SFML** | Simple C++ API, cross-platform, good 2D performance | Limited 3D, smaller community | 2D games, rapid prototyping |
| SDL2 | Industry standard, very portable | C API verbose in C++, more boilerplate | Low-level control needed |
| Allegro | Game-focused features | Smaller ecosystem, less modern | Retro-style games |

**SFML was chosen for:**
- Clean C++ object-oriented API
- Excellent 2D graphics performance
- Built-in support for textures, sprites, and basic audio
- Cross-platform compatibility (Windows, Linux, macOS)

#### UDP Networking for Real-time Games

**UDP vs TCP Trade-offs:**

```cpp
// UDP - Fast, connectionless (ideal for game state updates)
void Network::sendPlayerMovement(float dirX, float dirY) {
    // No acknowledgment needed - next frame sends updated position
    sendto(_sockfd, data.data(), data.size(), 0, ...);
}
```

**UDP Benefits:**
- Lower latency for real-time updates
- No connection overhead
- Natural packet loss handling (newer state overwrites old)

**TCP Use Cases:**
- Critical events (player join/leave, level changes)
- File transfers (maps, assets)

### Data Structure Choices

#### Component Storage: Hash Maps vs Arrays

```cpp
// Current: std::unordered_map<EntityId, T>
// O(1) access, memory efficient for sparse entities
// Automatic cleanup when entities destroyed
// Slight hash overhead

// Alternative: std::vector<T> indexed by EntityId
// Better cache locality for dense iteration
// Memory waste for destroyed entities
// Complex index management
```

The hash map approach was chosen for simplicity and memory efficiency in typical game scenarios with sparse entity distributions.

#### Deferred Destruction Pattern

**Problem:** Iterator invalidation during entity destruction
**Solution:** Mark-and-sweep approach

```cpp
// Safe: Mark for destruction during iteration
registry.view<Transform, Bullet>([&](EntityId id, Transform& t, Bullet& b) {
    if (b.lifetime <= 0) {
        registry.markForDestruction(id); // Safe marking
    }
});
// Later: registry.flushDestructions(); // Batch cleanup
```

---

## Engine API Documentation

### Core Classes

#### `ecs::Registry` - ECS Central Manager

The Registry manages all entities, components, and systems in the engine.

```cpp
namespace ecs {
class Registry {
public:
    // Entity Management
    EntityId createEntity();
    void destroyEntity(EntityId id);
    void markForDestruction(EntityId id);  // Safe destruction
    void flushDestructions();              // Batch cleanup
    
    // Component Management
    template<typename T>
    void addComponent(EntityId id, const T& component);
    
    template<typename T>
    T* getComponent(EntityId id);
    
    template<typename T>
    bool hasComponent(EntityId id) const;
    
    // System Queries
    template<typename... Components, typename Func>
    void view(Func func);
    
    // System Management
    void addSystem(std::unique_ptr<ISystem> system);
};
}
```

#### `Engine` - Main Controller

```cpp
class Engine {
public:
    // Lifecycle
    void run();                    // Start main game loop
    void update(float deltaTime);  // Update all systems
    void stop();                   // Stop engine
    
    // ECS Access
    ecs::Registry& registry();
    
    // Entity Creation Helpers
    ecs::EntityId createPlayerEntity(int playerId, float x, float y, 
                                   float speed, float windowWidth, float windowHeight);
    
    // Rendering
    void setRenderWindow(sf::RenderWindow* window);
    void renderECS();
};
```

### Component System

#### Core Components

```cpp
namespace ecs {
struct Transform {
    float x {0.0f}, y {0.0f};
    float width {0.0f}, height {0.0f};
};

struct Velocity {
    float vx {0.0f}, vy {0.0f};
};

struct Health {
    int value {100}, maxValue {100};
    bool alive {true};
};

struct Bullet {
    float speed {500.0f};
    float lifetime {3.0f};
    bool isSpecial {false};
    int damage {1};
};
}
```

#### Creating Custom Components

```cpp
// 1. Define component struct
struct CustomComponent {
    float customValue {0.0f};
    bool customFlag {false};
};

// 2. Use with registry
auto entityId = registry.createEntity();
registry.addComponent<CustomComponent>(entityId, {42.0f, true});

// 3. Query in systems
registry.view<Transform, CustomComponent>([](EntityId id, Transform& t, CustomComponent& c) {
    if (c.customFlag) {
        t.x += c.customValue;
    }
});
```

### System Architecture

#### Base System Interface

```cpp
namespace ecs {
class ISystem {
public:
    virtual ~ISystem() = default;
    virtual void update(Registry& registry, float deltaTime) = 0;
};
}
```

#### Creating Custom Systems

```cpp
class CustomSystem : public ecs::ISystem {
public:
    void update(ecs::Registry& registry, float deltaTime) override {
        registry.view<Transform, CustomComponent>([&](ecs::EntityId id, 
                                                     Transform& transform, 
                                                     CustomComponent& custom) {
            // System logic here
            if (custom.customFlag) {
                transform.x += custom.customValue * deltaTime;
            }
            
            // Safe entity destruction
            if (transform.x > 1024.0f) {
                registry.markForDestruction(id);
            }
        });
    }
};

// Register system
engine.registry().addSystem(std::make_unique<CustomSystem>());
```

### Resource Management

#### Template-Based Resource Manager

```cpp
template<typename T>
class ResourceManager {
public:
    std::shared_ptr<T> load(const std::string& path);
    void unload(const std::string& path);
    void clear();
};

// Usage
ResourceManager<sf::Texture> textureManager;
auto playerTexture = textureManager.load("assets/player.png");
```

### Animation System

```cpp
struct Animation {
    std::string name;
    std::vector<AnimationFrame> frames;
    bool loop {true};
};

class Animator {
public:
    void addAnimation(const Animation& anim);
    void play(const std::string& name);
    void update(float deltaTime);
    sf::IntRect currentFrameRect() const;
};
```

### Networking API

```cpp
class Network {
public:
    bool connect(const std::string& host, int port);
    void sendPlayerMovement(float dirX, float dirY);
    void sendPlayerAction(uint8_t action);
    bool receiveMessage(std::string& message);
};
```

---

## Tooling & Extensibility

### Build System

The engine uses CMake for cross-platform building with modular architecture:

```cmake
# Engine as static library
add_library(engine STATIC
    src/Engine.cpp
    src/ecs/Registry.cpp
    # ... other sources
)

target_include_directories(engine PUBLIC include)
target_link_libraries(engine sfml-graphics sfml-window sfml-system)
```

### Modular Design

#### Engine as Reusable Library

The engine is designed as a static library that can be linked to different applications:

```cpp
// In your game project
#include "engine/include/Engine.hpp"

class MyGame {
    Engine _engine;
public:
    void run() {
        auto playerId = _engine.createPlayerEntity(0, 100, 100, 200, 800, 600);
        while (_engine.isRunning()) {
            _engine.update(deltaTime);
        }
    }
};
```

#### Plugin Architecture Potential

The engine's design supports future plugin development:

```cpp
class IEnginePlugin {
public:
    virtual void initialize(Engine& engine) = 0;
    virtual std::string getName() const = 0;
};
```

### Debugging & Profiling

#### Debug Information

```cpp
#ifdef DEBUG
std::cout << "Active bullets: " << bulletCount << std::endl;
#endif
```

#### Performance Monitoring

```cpp
class Profiler {
public:
    class ScopedTimer { /* RAII timing */ };
    ScopedTimer time(const std::string& name);
    void printTimings();
};

// Usage
void Engine::update(float deltaTime) {
    auto timer = profiler.time("Movement System");
    // System update...
}
```

### Testing Framework

```cpp
void test_entity_creation() {
    ecs::Registry registry;
    auto entityId = registry.createEntity();
    registry.addComponent<ecs::Transform>(entityId, {100.0f, 200.0f, 32.0f, 32.0f});
    
    auto* transform = registry.getComponent<ecs::Transform>(entityId);
    assert(transform->x == 100.0f);
}
```

---

## Demo Implementation

### Simple Asteroid Game

To demonstrate the engine's reusability, here's a complete asteroid-style game implementation:

#### Custom Components

```cpp
struct Asteroid {
    float rotationSpeed {90.0f};
    int size {3}; // 1=small, 2=medium, 3=large
};

struct Ship {
    float thrustPower {300.0f};
    float angle {0.0f};
};

struct Projectile {
    float lifetime {2.0f};
};
```

#### Game Systems

```cpp
class ShipControlSystem : public ecs::ISystem {
public:
    void update(ecs::Registry& registry, float deltaTime) override {
        registry.view<ecs::Transform, ecs::Velocity, Ship, ecs::PlayerInput>([&](
            ecs::EntityId id, ecs::Transform& t, ecs::Velocity& v, Ship& ship, ecs::PlayerInput& input) {
            
            // Rotation
            if (input.moveLeft) ship.angle -= 180.0f * deltaTime;
            if (input.moveRight) ship.angle += 180.0f * deltaTime;
            
            // Thrust
            if (input.moveUp) {
                float radians = ship.angle * M_PI / 180.0f;
                v.vx += std::cos(radians) * ship.thrustPower * deltaTime;
                v.vy += std::sin(radians) * ship.thrustPower * deltaTime;
            }
            
            // Screen wrapping
            if (t.x < 0) t.x = 800;
            if (t.x > 800) t.x = 0;
        });
    }
};
```

#### Complete Game Class

```cpp
class AsteroidGame {
    Engine _engine;
    sf::RenderWindow _window;
    
public:
    AsteroidGame() : _window(sf::VideoMode(800, 600), "Asteroid Demo") {
        _engine.setRenderWindow(&_window);
        
        // Add custom systems
        _engine.registry().addSystem(std::make_unique<ShipControlSystem>());
        _engine.registry().addSystem(std::make_unique<AsteroidSystem>());
        
        initializeGame();
    }
    
    void run() {
        sf::Clock clock;
        while (_window.isOpen()) {
            float deltaTime = clock.restart().asSeconds();
            handleEvents();
            _engine.update(deltaTime);
            render();
        }
    }
};
```

### Engine Reusability Benefits

This demo showcases the engine's adaptability:

1. **Component Reuse**: Transform, Velocity work for any 2D game
2. **System Architecture**: Easy to add custom game logic without modifying engine
3. **Rendering Integration**: SFML rendering works seamlessly with custom components
4. **Performance**: ECS architecture scales well with entity count
5. **Extensibility**: New features added as components and systems

The modular design makes the engine suitable for various 2D game genres: platformers, puzzle games, RPGs, shoot-em-ups, and more.

---

## Conclusion

The R-Type engine demonstrates modern C++ game development practices through its ECS architecture, providing a solid foundation for 2D game development. Key strengths include:

- **Modern Architecture**: Type-safe ECS with efficient component storage
- **Cross-Platform**: SFML-based rendering works on Windows, Linux, macOS
- **Network-Ready**: Built-in UDP networking for multiplayer games
- **Extensible**: Easy to add new components, systems, and game logic
- **Performance-Conscious**: Cache-friendly data layout and deferred destruction

The engine serves as both a practical development tool and an educational resource for understanding modern game engine architecture.