# R-Type Game Engine

A modern C++20 implementation of the classic R-Type shoot'em up game, built with a powerful **Entity-Component-System (ECS)** architecture. This project features a complete game engine with networking capabilities, advanced graphics, and modular design.

![C++](https://img.shields.io/badge/C%2B%2B-20-blue.svg)
![SFML](https://img.shields.io/badge/SFML-2.5.1-green.svg)
![CMake](https://img.shields.io/badge/CMake-3.16%2B-orange.svg)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)

## Features

### Game Features
- **Classic R-Type Gameplay** - Side-scrolling shoot'em up with multiple enemy types
- **Multi-Level Progression** - 3 challenging levels with increasing difficulty
- **Boss Battles** - Epic boss encounters with unique mechanics
- **Force Weapon System** - Attachable pod with front/back positioning and detach mechanics
- **Special Weapons** - Normal and super-charged missiles with charge system
- **Difficulty Levels** - Easy, Normal, and Hard modes with dynamic stat adjustments
- **Versus Mode** - Competitive multiplayer mode with 60-second matches
- **Tutorial System** - Interactive 5-step tutorial for new players
- **Dynamic Enemies** - Multiple enemy types with unique movement patterns and behaviors
- **Explosion Effects** - Animated explosion system with particle effects
- **Audio System** - Background music and sound effects with volume control
- **Health System** - Player health with visual health bar and invulnerability frames

### Engine Architecture
- **Pure ECS Architecture** - Entity-Component-System for maximum flexibility and performance
- **Template-Based Components** - Type-safe, zero-overhead component system
- **Modular Systems** - Rendering, Physics, Audio, Input, and Networking systems
- **Resource Management** - Efficient texture and audio resource caching
- **Animation Framework** - Frame-based animation system with configurable timing
- **Collision Detection** - AABB collision system for precise hit detection

### Networking
- **Client-Server Architecture** - Multiplayer-ready UDP networking
- **Real-time Communication** - Low-latency game state synchronization
- **Scalable Design** - Server can handle multiple concurrent clients

### Graphics & UI
- **SFML Integration** - Hardware-accelerated 2D graphics
- **Scrolling Backgrounds** - Dynamic parallax scrolling effects
- **Sprite Animation** - Multi-frame sprite animation system
- **GUI System** - Main menu, settings, and in-game UI
- **Visual Effects** - Explosions, particle effects, and screen transitions

## Project Structure

```
rtype/
├── engine/           # Core ECS game engine
│   ├── include/ecs/     # ECS architecture
│   │   ├── core/        # Registry, Components, Systems
│   │   ├── components/  # Game components (Transform, Health, etc.)
│   │   ├── systems/     # Game systems (Movement, Collision, etc.)
│   │   └── utils/       # Utilities and factories
│   └── src/             # Engine implementation
├── client/           # Pure ECS game client
│   ├── include/         # Client headers (UI, Audio, etc.)
│   └── src/             # Client implementation (main.cpp)
├── server/           # Game server application
│   ├── include/         # Server headers
│   └── src/             # Server implementation
├── gui/              # GUI components
├── assets/           # Game assets
│   ├── textures/        # Sprites and backgrounds
│   ├── music/           # Audio files
│   └── fonts/           # Font files
├── tests/            # Unit tests
├── docs/             # Documentation
└── scripts/          # Build and utility scripts
```

## Quick Start

### Prerequisites

- **C++20 compatible compiler** (GCC 10+, Clang 12+, MSVC 2019+)
- **CMake 3.16+**
- **Conan 2.0** (for dependency management)
- **Git**

### Installation

1. **Clone the repository**
   ```bash
   git clone https://github.com/G-CPP-500-COT-5-1-rtype-5
   cd rtype
   ```

2. **Install dependencies**
   ```bash
   # Install Conan if not already installed
   pip install conan

   # Install system dependencies (Ubuntu/Debian)
   sudo apt-get update
   sudo apt-get install build-essential cmake git
   ```

3. **Build the project**
   ```bash
   # Use the provided build script (recommended)
   ./scripts/build.sh

   # Or build manually
   mkdir build && cd build
   conan install .. --build=missing
   cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake
   cmake --build . --config Release
   ```

### Running the Game

```bash
# Start the server (optional for single-player)
./build/server/rtype_server

# Start the client
./build/client/rtype_client
```

### Running Tests

```bash
cd build
./tests/rtype_tests
```

## Gameplay

### Controls

#### Basic Controls
- **Arrow Keys / WASD** - Move player ship
- **Space** - Fire normal bullets
- **Ctrl/Shift** - Fire super-charged missiles (when Force charged)
- **Escape** - Return to main menu

#### Force Weapon Controls
- **F** - Toggle Force on/off
- **B** - Switch Force between front/back
- **D** - Detach/Re-attach Force

#### Special Modes
- **V** - Activate Versus mode (during gameplay)

### Game Mechanics
- **Health System** - Player has 100 HP, enemies deal varying damage
- **Enemy Types**:
  - **Basic Enemies** - Simple movement patterns (2 HP)
  - **Zigzag Enemies** - Sinusoidal movement (2 HP)
  - **Wave Enemies** - Large amplitude waves (2 HP)
  - **Special Enemies** - Shooters and armored variants (variable HP)
  - **Boss Enemies** - Powerful end-level bosses (high HP)
- **Weapon System**:
  - Normal bullets (1 damage)
  - Super-charged missiles (higher damage, requires charge)
  - Force Weapon (attachable pod with multiple modes)
- **Level Progression** - 3 levels with increasing difficulty and enemy count
- **Difficulty Settings** - Easy, Normal, Hard (affects enemy stats and player damage)
- **Game Modes**:
  - Single Player
  - Cooperative Multiplayer
  - **Versus Mode** (60-second competitive matches)

For detailed information on each feature, see [FEATURES.md](FEATURES.md)

## ECS Architecture

The engine is built around a pure Entity-Component-System architecture:

### Core Components
```cpp
// Transform - Position, rotation, scale
struct Transform {
    float x, y, rotation;
    float scaleX, scaleY;
    float width, height;
};

// Health - HP management with invulnerability
struct Health {
    int current, maximum;
    bool alive, invulnerable;
    float invulnerabilityTimer;
};

// Velocity - Movement vector
struct Velocity {
    float vx, vy;
};
```

### Key Systems
- **MovementSystem** - Handles entity movement and physics
- **CollisionSystem** - Detects and resolves collisions
- **RenderSystem** - Manages sprite rendering and animations
- **AudioSystem** - Plays sounds and music
- **BulletSystem** - Manages projectile lifecycle
- **EnemySystem** - Controls enemy AI and behavior

### Usage Example
```cpp
// Create an entity with components
auto entity = registry.createEntity();
registry.addComponent<Transform>(entity, {100.0f, 200.0f});
registry.addComponent<Velocity>(entity, {50.0f, 0.0f});
registry.addComponent<Health>(entity, {100, 100, true});

// Query entities in systems
registry.view<Transform, Velocity>().forEach([](EntityId id, auto components) {
    auto [transform, velocity] = components;
    transform->x += velocity->vx * deltaTime;
    transform->y += velocity->vy * deltaTime;
});
```

## Networking

The game features a client-server architecture using UDP for real-time communication:

- **Server** (`rtype_server`) - Manages game state, enemy spawning, collision detection
- **Client** (`rtype_client`) - Handles input, rendering, and local prediction
- **Protocol** - Custom UDP protocol for low-latency communication

## Development

### Adding New Components
```cpp
// 1. Define component in engine/include/ecs/components/
struct NewComponent {
    float value;
    bool flag;
};

// 2. Use in systems
registry.addComponent<NewComponent>(entity, {42.0f, true});
auto* comp = registry.getComponent<NewComponent>(entity);
```

### Creating Custom Systems
```cpp
class CustomSystem : public ecs::System<CustomSystem> {
public:
    void update(ecs::Registry& registry, float deltaTime) override {
        registry.view<Transform, NewComponent>().forEach([&](EntityId id, auto components) {
            auto [transform, custom] = components;
            // System logic here
        });
    }
};
```

### Build Configuration

The project uses CMake with Conan for dependency management:

```cmake
# Main CMakeLists.txt
cmake_minimum_required(VERSION 3.16)
project(rtype)
set(CMAKE_CXX_STANDARD 20)

# Dependencies managed by Conan
find_package(sfml REQUIRED)
```

## Documentation

- **[FEATURES.md](FEATURES.md)** - Complete game features documentation (Difficulty, Force Weapon, Tutorial, Versus Mode)
- **[Advanced Gameplay Track #3](docs/ADVANCED_GAMEPLAY_TRACK3.md)** - Complete documentation of Track #3: Advanced Gameplay (Monsters, Levels, Bosses, Weapons, Gameplay Rules, Sound Design, Content Creation Tools)
- [Engine Architecture](docs/architecture.md) - Detailed ECS architecture explanation
- [Engine Documentation](docs/R-TYPE_ENGINE_DOCUMENTATION.md) - Complete engine technical documentation
- [Graphics System](docs/graphics.md) - Rendering and animation systems
- [Network Protocol](docs/protocol.md) - Client-server communication protocol
- [Accessibility](docs/accessibility.md) - Accessibility features and guidelines

## Testing

The project includes comprehensive unit tests:

```bash
# Run all tests
cd build && ./tests/rtype_tests

# Test specific components
./tests/rtype_tests --gtest_filter="EngineTest.*"
```

## Contributing

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

### Code Style
- Follow C++20 best practices
- Use meaningful variable and function names
- Document public APIs with comments
- Maintain consistent indentation (4 spaces)

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## Acknowledgments

- **SFML** - Simple and Fast Multimedia Library
- **Conan** - C++ package manager
- **CMake** - Cross-platform build system
- **R-Type** - Original game by Irem Corporation

---

**Built with modern C++20 and ECS architecture**
