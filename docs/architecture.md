# Architecture Overview

## Project Structure
```
.
├── assets/               # Game resources
├── client/              # Game client implementation
├── server/              # Game server implementation
├── engine/              # Core engine components
├── gui/                 # UI system
└── tools/               # Development tools
```

## Core Components

### Engine
- Main game loop management
- Entity management system
- Physics and collision detection (planned)

### ECS (Entity-Component-System)
- **Registry**: Central manager coordinating entities, components, and systems
- **Components**: Pure data structures (Transform, Velocity, Health, Player, Enemy, Bullet)
- **Systems**: Logic processors operating on component combinations
- **Entities**: Unique identifiers linking components together

### ECS Architecture
```
Registry
├── Entities (IDs)
├── Components
│   ├── Transform
│   ├── Velocity
│   ├── Health
│   ├── Player
│   ├── Enemy
│   ├── Bullet
│   └── Sprite
└── Systems
    ├── MovementSystem
    ├── CollisionSystem
    ├── RenderSystem
    ├── PlayerSystem
    ├── EnemySystem
    └── BulletSystem
```

## Client Architecture
- Player input handling
- Rendering system
- Network communication with server

## Server Architecture
- Game state management
- Client session handling
- Enemy spawning and management

## GUI Architecture
### Components
- GUI Manager
  - Gestion globale de l'interface
  - Système de menus
  - Gestion des états (pause, game over, etc.)

### Menu System
- Main Menu
- Pause Menu
- Settings Menu
- HUD (In-game interface)

### Implementation
```
GUI
├── Components
│   ├── Button
│   ├── Menu
│   ├── Label
│   └── Panel
└── Screens
    ├── MainMenu
    ├── PauseMenu
    └── HUD
```

### Integration
- Le GUI est intégré au client
- Communication avec le moteur via des événements
- Rendu indépendant du moteur de jeu
