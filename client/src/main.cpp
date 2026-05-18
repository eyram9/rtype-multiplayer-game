#include "../../engine/include/Engine.hpp"
#include "../../engine/include/Network.hpp"
#include "../../engine/include/ecs/core/Registry.hpp"
#include "../../engine/include/ecs/components/Transform.hpp"
#include "../../engine/include/ecs/components/Velocity.hpp"
#include "../../engine/include/ecs/components/Health.hpp"
#include "../../engine/include/ecs/components/Enemy.hpp"
#include "../../engine/include/ecs/components/Player.hpp"
#include "../../engine/include/ecs/components/Sprite.hpp"
#include "../../engine/include/ecs/components/Bullet.hpp"
#include "../../engine/include/ecs/components/Boss.hpp"
#include "../../engine/include/ecs/systems/CollisionSystem.hpp"
#include "../../engine/include/ecs/systems/EnemyMovementSystem.hpp"
#include "../../engine/include/ecs/systems/AnimationSystem.hpp"
#include "../../engine/include/ecs/systems/MovementSystem.hpp"
#include "../../engine/include/ecs/systems/BossSystem.hpp"
#include "../../engine/include/LevelManager.hpp"
#include "../../engine/include/LevelConfig.hpp"
#include "../../engine/include/GameplayRules.hpp"
#include "../../engine/include/ecs/components/HUD.hpp"
#include "../../engine/include/ecs/components/VersusStats.hpp"
#include "../../engine/include/ecs/systems/VersusSystem.hpp"
#include "../include/ScrollingBackground.hpp"
#include "../include/AudioManager.hpp"
#include "../include/MusicManager.hpp"
#include "../include/GameState.hpp"
#include "../include/MainMenu.hpp"
#include "../include/RoomMenu.hpp"
#include "../include/TutorialMenu.hpp"
#include "../include/SettingsMenu.hpp"
#include "../include/VersusHUD.hpp"
#include "../include/VersusResultsScreen.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <cmath>
#include <map>
#include <cstring>

class ECSRTypeClient {
private:
    sf::RenderWindow _window;
    Engine _engine;
    bool _running;

    GameStateManager _stateManager;
    std::unique_ptr<MainMenu> _mainMenu;
    std::unique_ptr<RoomMenu> _roomMenu;
    std::unique_ptr<TutorialMenu> _tutorialMenu;
    std::unique_ptr<SettingsMenu> _settingsMenu;
    std::unique_ptr<VersusResultsScreen> _versusResultsScreen;

    ecs::EntityId _playerId;
    std::vector<ecs::EntityId> _enemyEntities;
    std::vector<ecs::EntityId> _bulletEntities;
    std::map<ecs::EntityId, ecs::EntityId> _shineEffects; 
    std::map<uint32_t, ecs::EntityId> _remotePlayersMap; 

    ScrollingBackground _background;
    std::unique_ptr<AudioManager> _audioManager;
    std::unique_ptr<MusicManager> _musicManager;
    sf::Font _font;

    std::unique_ptr<Network> _network;
    bool _connectedToServer;
    float _lastMovementSendTime;
    float _lastPlayerX;
    float _lastPlayerY;
    std::map<uint32_t, ecs::EntityId> _serverEntityMap; 

    GameplayRules _gameplayRules;

    std::unique_ptr<ecs::CollisionSystem> _collisionSystem;
    std::unique_ptr<ecs::EnemyMovementSystem> _enemyMovementSystem;
    std::unique_ptr<ecs::AnimationSystem> _animationSystem;
    std::unique_ptr<ecs::MovementSystem> _movementSystem;
    std::unique_ptr<ecs::BossSystem> _bossSystem;
    std::unique_ptr<ecs::VersusSystem> _versusSystem;

    sf::Texture _playerBulletTexture;
    sf::Texture _enemyBulletTexture1;
    sf::Texture _enemyBulletTexture2;
    sf::Texture _enemyBulletTexture3;
    
    sf::Texture _forcePodTexture;

    sf::Shader _blurShader;
    bool _blurShaderLoaded;
    
    bool _gameInitialized;
    int _currentLevel;
    int _kills;
    int _basicKills{0};
    int _waveZigzagKills{0};
    int _basicSpawned{0};
    bool _bossSpawned;
    ecs::EntityId _bossId{0};
    float _enemySpawnTimer;
    float _enemySpawnInterval;

    ecs::EntityId _forcePodId {0};
    bool _forcePodActive {false};
    bool _forcePodAttachedFront {true};
    bool _forcePodAttached {true};  
    bool _forcePodDetached {false}; 
    bool _forcePodAttaching {false};
    float _forceAttachAnimT {0.0f};
    float _forceAttachAnimDuration {0.2f}; 
    float _forceChargeLevel {0.0f}; 

    std::unique_ptr<VersusHUD> _versusHUD;
    ecs::EntityId _versusStatsEntity {0};
    bool _versusMode {false};
    bool _versusResultsShown {false};

public:
    ECSRTypeClient() 
        : _window(sf::VideoMode(1024, 768), "R-Type - ECS Version"),
          _running(true),
          _gameInitialized(false),
          _currentLevel(1),
          _kills(0),
          _bossSpawned(false),
          _enemySpawnTimer(0.0f),
          _enemySpawnInterval(3.0f),
          _connectedToServer(false),
          _lastMovementSendTime(0.0f),
          _lastPlayerX(0.0f),
          _lastPlayerY(0.0f),
          _blurShaderLoaded(false) { 
        
        _window.setFramerateLimit(60);

        _audioManager = std::make_unique<AudioManager>();
        _musicManager = std::make_unique<MusicManager>(_audioManager.get());

        if (_musicManager->loadConfiguration("assets/music/music_config.json")) {
            _musicManager->loadUserPreferences("assets/music/user_music_prefs.json");
            
            _musicManager->setContext(MusicContext::MENU);
            _musicManager->playContextMusic();
            std::cout << "Music system initialized" << std::endl;
        } else {
            std::cerr << "Failed to load music system - continuing without contextual music" << std::endl;
        }

        _mainMenu = std::make_unique<MainMenu>(_window);
        _tutorialMenu = std::make_unique<TutorialMenu>(_window);
        _settingsMenu = std::make_unique<SettingsMenu>(_window, _audioManager.get(), _musicManager.get());
        _versusResultsScreen = std::make_unique<VersusResultsScreen>(_window);

        _roomMenu = nullptr;

        if (!_font.loadFromFile("assets/fonts/Breaking Road.ttf")) {
            std::cerr << "Warning: Could not load font" << std::endl;
        }

        const std::string blurFragmentShader = R"(
            uniform sampler2D texture;
            uniform vec2 textureSize;
            uniform float blurAmount;
            
            void main() {
                vec2 pixelSize = 1.0 / textureSize;
                vec4 color = vec4(0.0);
                float totalWeight = 0.0;

                float radius = blurAmount;
                for (float x = -radius; x <= radius; x += 1.0) {
                    for (float y = -radius; y <= radius; y += 1.0) {
                        vec2 offset = vec2(x, y) * pixelSize;
                        float weight = 1.0;
                        color += texture2D(texture, gl_TexCoord[0].xy + offset) * weight;
                        totalWeight += weight;
                    }
                }
                
                gl_FragColor = (color / totalWeight) * gl_Color;
            }
        )";
        
        if (_blurShader.loadFromMemory(blurFragmentShader, sf::Shader::Fragment)) {
            _blurShaderLoaded = true;
            _blurShader.setUniform("blurAmount", 2.0f);
            std::cout << "Blur shader loaded successfully" << std::endl;
        } else {
            std::cerr << "Failed to load blur shader - remote players will render without blur" << std::endl;
        }

        _network = std::make_unique<Network>();
        if (_network->connect("127.0.0.1", 4242)) {
            _connectedToServer = true;
            std::cout << "Connected to server at 127.0.0.1:4242" << std::endl;
            
            _network->sendMessage("connect");
            
            _roomMenu = std::make_unique<RoomMenu>(_window, _network.get());
        } else {
            std::cerr << "Failed to connect to server - continuing in offline mode" << std::endl;
            _connectedToServer = false;
        }
        
        std::cout << "R-Type ECS Client started - Main Menu displayed" << std::endl;
    }

    void initializeECS() {
        
        auto& registry = _engine.getECSRegistry();

        _collisionSystem = std::make_unique<ecs::CollisionSystem>();
        _collisionSystem->initialize(registry);
        
        _enemyMovementSystem = std::make_unique<ecs::EnemyMovementSystem>();
        _enemyMovementSystem->initialize(registry);
        
        _animationSystem = std::make_unique<ecs::AnimationSystem>();
        _animationSystem->initialize(registry);
        
        _movementSystem = std::make_unique<ecs::MovementSystem>();
        _movementSystem->initialize(registry);
        
        _bossSystem = std::make_unique<ecs::BossSystem>();
        _bossSystem->initialize(registry);
        
        _versusSystem = std::make_unique<ecs::VersusSystem>();
        
        _engine.initializeECSSystems();

        if (!_background.initialize("assets/textures/back1.jpg", 1024.0f, 768.0f)) {
            std::cerr << "Warning: Could not load background" << std::endl;
        }

        if (_audioManager) {
            _audioManager->loadSound("bullet_shot", "assets/music/bullet_shot.wav");
            _audioManager->loadSound("special_bullet_shot", "assets/music/special_bullet_shot.wav");

            _audioManager->loadSound("enemy_explosion", "assets/music/Coup de feu de 357 magnum 9 mm.mp3");
            _audioManager->loadSound("boss_intro", "assets/music/Coup de feu de beretta m12 9 mm .mp3");
            _audioManager->loadSound("force_attach", "assets/music/bullet_shot.wav");
            _audioManager->loadSound("force_detach", "assets/music/bullet_shot.wav");
            _audioManager->loadSound("level_transition", "assets/music/bullet_shot.wav");
            _audioManager->loadSound("powerup_collect", "assets/music/special_bullet_shot.wav");
        }

        loadSharedTextures();

        createPlayerWithSprite();

        if (!_connectedToServer) {
            createEnemiesWithSprites();
        }
        
        _gameInitialized = true;
        std::cout << "ECS R-Type client initialized with graphics!" << std::endl;
    }
    
    void run() {
        sf::Clock clock;
        
        while (_running && _window.isOpen()) {
            float deltaTime = clock.restart().asSeconds();
            
            handleEvents();
            update(deltaTime);
            render();
        }
    }
    
    void handleEvents() {
        sf::Event event;
        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                _running = false;
                _window.close();
                return;
            }
            
            switch (_stateManager.getCurrentState()) {
                case AppState::MAIN_MENU:
                    _mainMenu->handleEvent(event);
                    break;
                    
                case AppState::ROOM_MENU:
                    if (_roomMenu) {
                        _roomMenu->handleEvent(event);
                    }
                    break;
                    
                case AppState::TUTORIAL:
                    _tutorialMenu->handleEvent(event);
                    break;
                    
                case AppState::SETTINGS_MENU:
                    _settingsMenu->handleEvent(event);
                    break;
                    
                case AppState::PLAYING:
                    handleGameEvents(event);
                    break;
                    
                case AppState::GAME_OVER:
                    if (_versusMode && _versusResultsScreen) {
                        _versusResultsScreen->handleEvent(event);
                    }
                    break;
                    
                default:
                    break;
            }
        }
    }
    
    void handleGameEvents(const sf::Event& event) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) {
                std::cout << "Game paused - Returning to main menu" << std::endl;
                _stateManager.setState(AppState::MAIN_MENU);
                return;
            }
            
            if (event.key.code == sf::Keyboard::V && !_versusMode) {
                startVersusMode();
            }
        }
    }
    
    void update(float deltaTime) {
        
        checkStateTransitions();
        
        switch (_stateManager.getCurrentState()) {
            case AppState::MAIN_MENU:
                _mainMenu->update(deltaTime);
                break;
                
            case AppState::ROOM_MENU:
                if (_roomMenu) {
                    _roomMenu->update(deltaTime);
                }
                break;
                
            case AppState::TUTORIAL:
                _tutorialMenu->update(deltaTime);
                break;
                
            case AppState::SETTINGS_MENU:
                _settingsMenu->update(deltaTime);
                break;
                
            case AppState::PLAYING:
                updateGame(deltaTime);
                break;
                
            case AppState::GAME_OVER:
                if (_versusMode && _versusResultsScreen) {
                    _versusResultsScreen->update(deltaTime);

                    AppState nextAction = _versusResultsScreen->getNextAction();
                    if (nextAction != AppState::GAME_OVER) {
                        _stateManager.setState(nextAction);
                        _versusResultsScreen->resetAction();
                        _versusMode = false;  
                        _versusResultsShown = false;
                    }
                }
                break;
                
            default:
                break;
        }
    }
    
    void updateGame(float deltaTime) {
        if (!_gameInitialized) return;

        if (_connectedToServer && _network) {
            processNetworkMessages();
        }

        _background.update(deltaTime);

        handlePlayerInput(deltaTime);

        auto& registry = _engine.getECSRegistry();

        if (_movementSystem) {
            _movementSystem->update(registry, deltaTime);
        }

        if (_enemyMovementSystem) {
            _enemyMovementSystem->update(registry, deltaTime);
        }

        if (_bossSystem) {
            _bossSystem->update(registry, deltaTime);
        }

        if (_animationSystem) {
            _animationSystem->update(registry, deltaTime);
        }

        if (_collisionSystem) {
            _collisionSystem->update(registry, deltaTime);
        }

        if (_versusMode && _versusSystem) {
            _versusSystem->update(registry, deltaTime);

            if (_versusHUD) {
                auto* stats = registry.getComponent<ecs::VersusStats>(_versusStatsEntity);
                if (stats) {
                    _versusHUD->update(*stats);
                    
                    if (stats->gameEnded && !_versusResultsShown) {
                        _versusResultsShown = true;
                        
                        int localPlayerId = 0;
                        auto* playerComponent = registry.getComponent<ecs::Player>(_playerId);
                        if (playerComponent) {
                            localPlayerId = playerComponent->playerId;
                        }
                        
                        _versusResultsScreen->setResults(*stats, localPlayerId);
                        _stateManager.setState(AppState::GAME_OVER);
                    }
                }
            }
        }

        registry.forEach<ecs::Health>([&](ecs::EntityId id, auto components) {
            auto [health] = components;
            if (health) {
                health->updateInvulnerability(deltaTime);
            }
        });

        _engine.update(deltaTime);

        cleanupOffScreenEntities();

        if (!_connectedToServer) {
            updateEnemySpawning(deltaTime);
        }

        if (_currentLevel >= 2) {
            updateEnemyShooting(deltaTime);
        }

        checkGameState();
        
        updateForcePodFollow(deltaTime);
    }

    void updateForcePodFollow(float deltaTime) {
        if (!_forcePodActive) return;
        auto& registry = _engine.getECSRegistry();
        auto* playerTransform = registry.getComponent<ecs::Transform>(_playerId);
        auto* podTransform = registry.getComponent<ecs::Transform>(_forcePodId);
        auto* podSprite = registry.getComponent<ecs::Sprite>(_forcePodId);
        auto* podVelocity = registry.getComponent<ecs::Velocity>(_forcePodId);
        if (!playerTransform || !podTransform) return;

        if (_forcePodDetached) {
            
            if (podSprite) {
                podSprite->updateAnimation(deltaTime);
            }
            return;
        }

        float targetX, targetY;
        if (_forcePodAttachedFront) {
            targetX = playerTransform->x + 48.0f; 
        } else {
            targetX = playerTransform->x - 48.0f; 
        }
        targetY = playerTransform->y;

        if (_forcePodAttaching) {
            _forceAttachAnimT += deltaTime / _forceAttachAnimDuration;
            if (_forceAttachAnimT >= 1.0f) {
                _forceAttachAnimT = 1.0f;
                _forcePodAttaching = false;
            }
            
            float t = _forceAttachAnimT;
            float ease = 1.0f - (1.0f - t) * (1.0f - t);
            podTransform->x = podTransform->x + (targetX - podTransform->x) * ease;
            podTransform->y = podTransform->y + (targetY - podTransform->y) * ease;
        } else {
            podTransform->x = targetX;
            podTransform->y = targetY;
        }

        if (podSprite) {
            podSprite->updateAnimation(deltaTime);
        }

        if (_forcePodAttached && _forceChargeLevel < 1.0f) {
            _forceChargeLevel += deltaTime * 0.1f; 
            if (_forceChargeLevel > 1.0f) {
                _forceChargeLevel = 1.0f;
            }
        }
    }
    
    void checkStateTransitions() {
        AppState previousState = _stateManager.getCurrentState();
        
        if (_stateManager.getCurrentState() == AppState::MAIN_MENU) {
            AppState action = _mainMenu->getSelectedAction();
            if (action != AppState::MAIN_MENU) {
                _stateManager.setState(action);
                _mainMenu->resetAction();
                
                updateMusicContext(action);
            }
        }
        
        if (_stateManager.getCurrentState() == AppState::ROOM_MENU && _roomMenu) {
            AppState action = _roomMenu->getSelectedAction();
            if (action != AppState::ROOM_MENU) {
                if (action == AppState::PLAYING && _roomMenu->isRoomJoined()) {
                    initializeGame();
                }
                _stateManager.setState(action);
                _roomMenu->resetAction();
                
                updateMusicContext(action);
            }
        }
        
        if (_stateManager.getCurrentState() == AppState::TUTORIAL) {
            AppState action = _tutorialMenu->getSelectedAction();
            if (action != AppState::TUTORIAL) {
                if (action == AppState::PLAYING) {
                    initializeGame();
                }
                _stateManager.setState(action);
                _tutorialMenu->resetAction();
                
                updateMusicContext(action);
            }
        }
        
        if (_stateManager.getCurrentState() == AppState::SETTINGS_MENU) {
            AppState action = _settingsMenu->getSelectedAction();
            if (action != AppState::SETTINGS_MENU) {
                
                int diffLevel = _settingsMenu->getDifficultyLevel();
                _gameplayRules.difficulty = static_cast<DifficultyLevel>(diffLevel);
                std::cout << "Difficulty set to: " << _gameplayRules.getDifficultyName() << std::endl;
                
                _stateManager.setState(action);
                _settingsMenu->resetAction();
                
                updateMusicContext(action);
            }
        }
    }
    
    void updateMusicContext(AppState newState) {
        if (!_musicManager) return;
        
        switch (newState) {
            case AppState::MAIN_MENU:
            case AppState::ROOM_MENU:
                _musicManager->setContext(MusicContext::MENU);
                _musicManager->playContextMusic();
                break;
                
            case AppState::SETTINGS_MENU:
                _musicManager->setContext(MusicContext::SETTINGS);
                _musicManager->playContextMusic();
                break;
                
            case AppState::PLAYING:
                
                if (_bossSpawned) {
                    _musicManager->setContext(MusicContext::BOSS);
                } else {
                    _musicManager->setContext(MusicContext::COMBAT);
                }
                _musicManager->playContextMusic();
                break;
                
            case AppState::GAME_OVER:
                _musicManager->setContext(MusicContext::GAME_OVER);
                _musicManager->playContextMusic();
                break;
                
            default:
                break;
        }
    }
    
    void initializeGame() {
        if (!_gameInitialized) {
            initializeECS();
            _gameInitialized = true;
        }
    }
    
    void startVersusMode() {
        if (!_gameInitialized) {
            initializeGame();
        }
        
        auto& registry = _engine.getECSRegistry();
        
        _versusMode = true;
        _versusResultsShown = false;
        _gameplayRules.gameMode = GameMode::VERSUS;
        
        _versusStatsEntity = _versusSystem->createVersusGame(registry, 60.0f);
        
        auto* playerComponent = registry.getComponent<ecs::Player>(_playerId);
        if (playerComponent) {
            _versusSystem->registerPlayer(registry, playerComponent->playerId, "Player 1");
        }
        
        for (const auto& [serverId, entityId] : _remotePlayersMap) {
            auto* remotePlayer = registry.getComponent<ecs::Player>(entityId);
            if (remotePlayer) {
                _versusSystem->registerPlayer(registry, remotePlayer->playerId, 
                                             "Player " + std::to_string(remotePlayer->playerId));
            }
        }
        
        _versusHUD = std::make_unique<VersusHUD>();
    }
    
    void handlePlayerInput(float deltaTime) {
        auto& registry = _engine.getECSRegistry();
        auto* playerComponent = registry.getComponent<ecs::Player>(_playerId);
        auto* velocity = registry.getComponent<ecs::Velocity>(_playerId);
        auto* transform = registry.getComponent<ecs::Transform>(_playerId);
        
        if (!playerComponent || !velocity || !transform) return;

        velocity->vx = 0.0f;
        velocity->vy = 0.0f;
        
        float newVx = 0.0f;
        float newVy = 0.0f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) || sf::Keyboard::isKeyPressed(sf::Keyboard::A)) {
            newVx = -playerComponent->speed;
            velocity->vx = newVx;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) || sf::Keyboard::isKeyPressed(sf::Keyboard::D)) {
            newVx = playerComponent->speed;
            velocity->vx = newVx;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) || sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
            newVy = -playerComponent->speed;
            velocity->vy = newVy;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) || sf::Keyboard::isKeyPressed(sf::Keyboard::S)) {
            newVy = playerComponent->speed;
            velocity->vy = newVy;
        }

        static float movementSendTimer = 0.0f;
        movementSendTimer += deltaTime;
        
        if (_connectedToServer && _network) {
            float posChange = std::abs(transform->x - _lastPlayerX) + std::abs(transform->y - _lastPlayerY);

            if (posChange > 5.0f || movementSendTimer >= 0.1f) {
                _network->sendPlayerMovement(transform->x, transform->y);
                _lastPlayerX = transform->x;
                _lastPlayerY = transform->y;
                movementSendTimer = 0.0f;
            }
        }

        static float shootCooldown = 0.0f;
        shootCooldown -= deltaTime;
        
        if (!_forcePodActive) {
            
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && shootCooldown <= 0.0f) {
                auto* transform = registry.getComponent<ecs::Transform>(_playerId);
                if (transform) {
                    
                    createBulletWithSprite(transform->x + 32.0f, transform->y, 400.0f, 0.0f, true, false);
                    shootCooldown = 0.2f; 

                    if (_connectedToServer && _network) {
                        _network->sendPlayerAction(0); 
                    }
                }
            }
        } else if (!_forcePodDetached) {
            
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && shootCooldown <= 0.0f) {
                auto* podTransform = registry.getComponent<ecs::Transform>(_forcePodId);
                if (podTransform) {
                    float vx, vy = 0.0f;
                    if (_forcePodAttachedFront) {
                        
                        vx = 500.0f;
                        createBulletWithSprite(podTransform->x + 16.0f, podTransform->y, vx, vy, true, true);
                    } else {
                        
                        vx = -500.0f;
                        createBulletWithSprite(podTransform->x - 16.0f, podTransform->y, vx, vy, true, true);
                    }
                    shootCooldown = 0.35f; 
                }
            }
        }

        static float specialShootCooldown = 0.0f;
        specialShootCooldown -= deltaTime;
        
        if ((sf::Keyboard::isKeyPressed(sf::Keyboard::LControl) || sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) 
            && specialShootCooldown <= 0.0f && _forceChargeLevel > 0.5f) {
            auto* transform = registry.getComponent<ecs::Transform>(_playerId);
            if (transform) {
                
                createBulletWithSprite(transform->x + 32.0f, transform->y, 600.0f, 0.0f, true, true);
                _forceChargeLevel = 0.0f; 
                specialShootCooldown = 0.5f; 

                if (_connectedToServer && _network) {
                    _network->sendPlayerAction(1); 
                }
            }
        }

        static bool prevF = false;
        bool curF = sf::Keyboard::isKeyPressed(sf::Keyboard::F);
        if (curF && !prevF) {
            if (_forcePodActive) {
                
                if (registry.isEntityValid(_forcePodId)) {
                    registry.markForDestruction(_forcePodId);
                }
                _forcePodActive = false;
                _forcePodAttaching = false;
                _forceAttachAnimT = 0.0f;
                _forcePodDetached = false;
                _forceChargeLevel = 0.0f;
                
                if (_audioManager) _audioManager->playSound("force_detach");
            } else {
                attachForcePodToFront();
                
                if (_audioManager) _audioManager->playSound("force_attach");
            }
        }
        prevF = curF;

        static bool prevB = false;
        bool curB = sf::Keyboard::isKeyPressed(sf::Keyboard::B);
        if (curB && !prevB && _forcePodActive && !_forcePodDetached) {
            _forcePodAttachedFront = !_forcePodAttachedFront;
            _forcePodAttaching = true;
            _forceAttachAnimT = 0.0f;
            
            if (_audioManager) _audioManager->playSound("force_attach");
        }
        prevB = curB;

        static bool prevD = false;
        bool curD = sf::Keyboard::isKeyPressed(sf::Keyboard::D);
        if (curD && !prevD && _forcePodActive) {
            if (_forcePodDetached) {
                
                _forcePodDetached = false;
                _forcePodAttaching = true;
                _forceAttachAnimT = 0.0f;
                auto* podVelocity = registry.getComponent<ecs::Velocity>(_forcePodId);
                if (podVelocity) {
                    podVelocity->vx = 0.0f;
                    podVelocity->vy = 0.0f;
                }
                
                if (_audioManager) _audioManager->playSound("force_attach");
            } else {
                
                _forcePodDetached = true;
                _forcePodAttaching = false;
                auto* podVelocity = registry.getComponent<ecs::Velocity>(_forcePodId);
                if (podVelocity) {
                    
                    podVelocity->vx = _forcePodAttachedFront ? 150.0f : -150.0f;
                    podVelocity->vy = 0.0f;
                }
                
                if (_audioManager) _audioManager->playSound("force_detach");
            }
        }
        prevD = curD;
    }
    
    void cleanupOffScreenEntities() {
        auto& registry = _engine.getECSRegistry();

        for (auto it = _bulletEntities.begin(); it != _bulletEntities.end();) {
            if (!registry.isEntityValid(*it)) {
                
                auto shineIt = _shineEffects.find(*it);
                if (shineIt != _shineEffects.end()) {
                    if (registry.isEntityValid(shineIt->second)) {
                        registry.markForDestruction(shineIt->second);
                    }
                    _shineEffects.erase(shineIt);
                }
                it = _bulletEntities.erase(it);
            } else {
                ++it;
            }
        }

        for (auto it = _enemyEntities.begin(); it != _enemyEntities.end();) {
            if (!registry.isEntityValid(*it)) {
                it = _enemyEntities.erase(it);
            } else {
                ++it;
            }
        }
    }
    
    void createPlayerWithSprite() {
        auto& registry = _engine.getECSRegistry();

        _playerId = registry.createEntity();

        ecs::Transform transform{100.0f, 400.0f, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f};
        registry.addComponent<ecs::Transform>(_playerId, transform);

        ecs::Velocity velocity{0.0f, 0.0f, 200.0f};
        registry.addComponent<ecs::Velocity>(_playerId, velocity);

        ecs::Health health{1000, 1000, true, false};
        registry.addComponent<ecs::Health>(_playerId, health);

        ecs::Player player(1, 1024.0f, 768.0f);
        registry.addComponent<ecs::Player>(_playerId, player);

        ecs::Sprite sprite;
        if (sprite.loadFromFiles("assets/textures/shipSprite/ship", ".gif", 4)) {
            sprite.setAnimationParams(1.0f / 12.0f, true); 
            registry.addComponent<ecs::Sprite>(_playerId, sprite);
        } else {
            std::cerr << "Failed to load player sprite!" << std::endl;
        }
    }
    
    ecs::EntityId createRemotePlayerWithSprite(float x, float y, uint32_t serverPlayerId) {
        auto& registry = _engine.getECSRegistry();

        ecs::EntityId remotePlayerId = registry.createEntity();

        ecs::Transform transform{x, y, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f};
        registry.addComponent<ecs::Transform>(remotePlayerId, transform);

        ecs::Velocity velocity{0.0f, 0.0f, 200.0f};
        registry.addComponent<ecs::Velocity>(remotePlayerId, velocity);

        ecs::Health health{1000, 1000, true, false};
        registry.addComponent<ecs::Health>(remotePlayerId, health);

        ecs::Player player(1, 1024.0f, 768.0f);
        registry.addComponent<ecs::Player>(remotePlayerId, player);

        ecs::Sprite sprite;
        if (sprite.loadFromFiles("assets/textures/shipSprite/ship", ".gif", 4)) {
            sprite.setAnimationParams(1.0f / 12.0f, true); 
            registry.addComponent<ecs::Sprite>(remotePlayerId, sprite);
        } else {
            std::cerr << "Failed to load remote player sprite!" << std::endl;
        }

        _remotePlayersMap[serverPlayerId] = remotePlayerId;
        
        std::cout << "[Client] Created remote player entity #" << remotePlayerId 
                  << " for server player #" << serverPlayerId << " at (" << x << "," << y << ")" << std::endl;
        
        return remotePlayerId;
    }
    
    ecs::EntityId createEnemyWithSprite(float x, float y, ecs::EnemyType type, ecs::SpawnSide spawnSide, float speed, int health = 2) {
        auto& registry = _engine.getECSRegistry();
        
        auto enemyId = registry.createEntity();

        float adjustedSpeed = _gameplayRules.getEnemySpeed(speed);
        int adjustedHealth = static_cast<int>(_gameplayRules.getEnemyHealth(health));

        ecs::Transform transform{x, y, 0.0f, 1.0f, 1.0f, 32.0f, 32.0f};
        registry.addComponent<ecs::Transform>(enemyId, transform);

        ecs::Velocity velocity{0.0f, 0.0f, adjustedSpeed};
        switch (spawnSide) {
            case ecs::SpawnSide::RIGHT:
                velocity.vx = -adjustedSpeed;
                break;
            case ecs::SpawnSide::TOP:
                velocity.vy = adjustedSpeed;
                break;
            case ecs::SpawnSide::BOTTOM:
                velocity.vy = -adjustedSpeed;
                break;
        }
        registry.addComponent<ecs::Velocity>(enemyId, velocity);

        ecs::Health enemyHealth{adjustedHealth, adjustedHealth, true, false};
        enemyHealth.invulnerabilityDuration = 0.0f; 
        registry.addComponent<ecs::Health>(enemyId, enemyHealth);

        ecs::Enemy enemy{static_cast<int>(_enemyEntities.size()), type, spawnSide, 0.0f};

        if (type == ecs::EnemyType::SHOOTER || _currentLevel >= 2) {
            float shootInterval = 2.0f + (rand() % 3); 
            enemy.enableShooting(shootInterval);
        }
        
        registry.addComponent<ecs::Enemy>(enemyId, enemy);

        ecs::Sprite sprite;
        bool spriteLoaded = false;
        
        switch (type) {
            case ecs::EnemyType::BASIC:
            case ecs::EnemyType::ZIGZAG:
            case ecs::EnemyType::WAVE:
                if (sprite.loadFromFiles("assets/textures/basic/enemy", ".gif", 5)) {
                    sprite.setAnimationParams(1.0f / 8.0f, true); 
                    spriteLoaded = true;
                }
                break;
                
            case ecs::EnemyType::SHOOTER:
                if (sprite.loadFromFiles("assets/textures/special/shooter", ".gif", 3)) {
                    sprite.setAnimationParams(0.15f, true); 
                    spriteLoaded = true;
                    transform.width = 40.0f;
                    transform.height = 40.0f;
                }
                break;
                
            case ecs::EnemyType::BIG_ENEMY:
                if (sprite.loadFromFiles("assets/textures/big-Enemy/grand", ".gif", 1)) {
                    sprite.setAnimationParams(0.2f, true); 
                    spriteLoaded = true;
                    transform.width = 64.0f;
                    transform.height = 64.0f;
                }
                break;
        }
        
        if (spriteLoaded) {
            registry.addComponent<ecs::Sprite>(enemyId, sprite);
        }

        registry.addComponent<ecs::Transform>(enemyId, transform);
        
        _enemyEntities.push_back(enemyId);
        
        return enemyId;
    }
    
    void createEnemiesWithSprites() {
        
        for (int i = 0; i < 3; ++i) {
            float x = 1000.0f + i * 200.0f;
            float y = 100.0f + i * 150.0f;
            createEnemyWithSprite(x, y, ecs::EnemyType::BASIC, ecs::SpawnSide::RIGHT, 120.0f, 2);
        }
        
        for (int i = 0; i < 2; ++i) {
            float x = 1200.0f + i * 300.0f;
            float y = 200.0f + i * 200.0f;
            createEnemyWithSprite(x, y, ecs::EnemyType::ZIGZAG, ecs::SpawnSide::RIGHT, 100.0f, 2);
        }
    }
    
    void createBulletWithSprite(float x, float y, float vx, float vy, bool isPlayerBullet = true, bool isSpecial = false) {
        auto& registry = _engine.getECSRegistry();
        
        auto bulletId = registry.createEntity();

        ecs::Transform transform{x, y, 0.0f, 1.0f, 1.0f, 16.0f, 16.0f};
        registry.addComponent<ecs::Transform>(bulletId, transform);

        ecs::Velocity velocity{vx, vy, std::sqrt(vx*vx + vy*vy)};
        registry.addComponent<ecs::Velocity>(bulletId, velocity);

        ecs::BulletType bulletType = isPlayerBullet ? 
            (isSpecial ? ecs::BulletType::SPECIAL : ecs::BulletType::NORMAL) : 
            ecs::BulletType::ENEMY_BULLET;
        
        ecs::Bullet bullet(bulletType, velocity.getSpeed(), 3.0f, isSpecial ? 2 : 1);
        bullet.setOwner(_playerId, isPlayerBullet);
        registry.addComponent<ecs::Bullet>(bulletId, bullet);

        ecs::Sprite sprite;
        sprite.active = true;
        sprite.visible = true;
        sprite.centerOrigin = true;
        
        if (isPlayerBullet) {
            
            sprite.sprite.setTexture(_playerBulletTexture);
            sprite.frameCount = 1;
            
            if (isSpecial) {
                sprite.setColor(sf::Color(255, 255, 100)); 
            } else {
                sprite.setColor(sf::Color::White); 
            }

            auto bounds = sprite.sprite.getLocalBounds();
            sprite.sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
            
        } else {
            
            int textureIndex = rand() % 3;
            switch (textureIndex) {
                case 0:
                    sprite.sprite.setTexture(_enemyBulletTexture1);
                    break;
                case 1:
                    sprite.sprite.setTexture(_enemyBulletTexture2);
                    break;
                case 2:
                    sprite.sprite.setTexture(_enemyBulletTexture3);
                    break;
            }
            sprite.frameCount = 1;

            auto bounds = sprite.sprite.getLocalBounds();
            sprite.sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
        }

        registry.addComponent<ecs::Sprite>(bulletId, sprite);
        
        _bulletEntities.push_back(bulletId);

        if (_audioManager && isPlayerBullet) {
            if (isSpecial) {
                _audioManager->playSound("special_bullet_shot");
            } else {
                _audioManager->playSound("bullet_shot");
            }
        }
    }
    
    void loadSharedTextures() {
        
        if (!_playerBulletTexture.loadFromFile("assets/textures/blue_bullet/blue0.gif")) {
            std::cerr << "Failed to load player bullet texture" << std::endl;
        } else {
            _playerBulletTexture.setSmooth(false);
            std::cout << "Player bullet texture loaded successfully" << std::endl;
        }

        if (!_enemyBulletTexture1.loadFromFile("assets/textures/enemy-bullet/bullet.gif")) {
            std::cerr << "Failed to load enemy bullet texture 1" << std::endl;
        } else {
            _enemyBulletTexture1.setSmooth(false);
        }
        
        if (!_enemyBulletTexture2.loadFromFile("assets/textures/enemy-bullet/bullet1.gif")) {
            std::cerr << "Failed to load enemy bullet texture 2" << std::endl;
        } else {
            _enemyBulletTexture2.setSmooth(false);
        }
        
        if (!_enemyBulletTexture3.loadFromFile("assets/textures/enemy-bullet/bullet2.gif")) {
            std::cerr << "Failed to load enemy bullet texture 3" << std::endl;
        } else {
            _enemyBulletTexture3.setSmooth(false);
        }

        _forcePodTexture.loadFromFile("assets/textures/force-pods/force_pod.gif");
    }

    void attachForcePodToFront() {
        auto& registry = _engine.getECSRegistry();
        auto* playerTransform = registry.getComponent<ecs::Transform>(_playerId);
        if (!playerTransform) return;
        _forcePodAttachedFront = true;

        if (!_forcePodActive || !registry.isEntityValid(_forcePodId)) {
            
            _forcePodId = registry.createEntity();
            ecs::Transform podTransform{playerTransform->x, playerTransform->y, 0.0f, 1.0f, 1.0f, 24.0f, 24.0f};
            registry.addComponent<ecs::Transform>(_forcePodId, podTransform);

            ecs::Velocity podVelocity{0.0f, 0.0f, 0.0f};
            registry.addComponent<ecs::Velocity>(_forcePodId, podVelocity);

            ecs::Sprite podSprite;
            podSprite.active = true;
            podSprite.visible = true;
            podSprite.centerOrigin = true;
            
            std::vector<std::string> podFrames = {
                "assets/textures/force-pods/force_pod.gif",
                "assets/textures/force-pods/force_pod1.gif",
                "assets/textures/force-pods/force_pod2.gif"
            };
            for (const auto& path : podFrames) {
                sf::Texture tex;
                if (tex.loadFromFile(path)) {
                    tex.setSmooth(false);
                    podSprite.frames.push_back(std::move(tex));
                }
            }
            podSprite.frameCount = static_cast<int>(podSprite.frames.size());
            if (podSprite.frameCount > 0) {
                podSprite.sprite.setTexture(podSprite.frames[0]);
            } else {
                
                podSprite.sprite.setTexture(_forcePodTexture);
                podSprite.frameCount = 1;
            }
            podSprite.setAnimationParams(0.12f, true); 
            auto bounds = podSprite.sprite.getLocalBounds();
            podSprite.sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
            registry.addComponent<ecs::Sprite>(_forcePodId, podSprite);

            _forcePodActive = true;
        }

        _forcePodAttaching = true;
        _forceAttachAnimT = 0.0f;
    }
    
    void updateEnemyShooting(float deltaTime) {
        auto& registry = _engine.getECSRegistry();

        ecs::Transform* playerTransform = nullptr;
        registry.forEach<ecs::Transform, ecs::Player>([&](ecs::EntityId id, auto components) {
            auto [transform, player] = components;
            if (transform && player) {
                playerTransform = transform;
            }
        });
        
        if (!playerTransform) return; 

        registry.forEach<ecs::Transform, ecs::Enemy>([&](ecs::EntityId id, auto components) {
            auto [transform, enemy] = components;
            if (transform && enemy && enemy->canShoot) {
                enemy->updateShootTimer(deltaTime);
                
                if (enemy->canShootNow()) {
                    
                    float dx = playerTransform->x - transform->x;
                    float dy = playerTransform->y - transform->y;
                    float distance = std::sqrt(dx*dx + dy*dy);
                    
                    if (distance > 0 && distance < 600.0f) { 
                        
                        dx /= distance;
                        dy /= distance;

                        float bulletSpeed = 200.0f;
                        createBulletWithSprite(transform->x, transform->y, 
                                             dx * bulletSpeed, dy * bulletSpeed, 
                                             false, false); 
                        
                        enemy->resetShootTimer();
                    }
                }
            }
        });
    }

    void createShineEffect(ecs::Registry& registry, ecs::EntityId bulletId, float x, float y) {
        
    }
    
    void checkGameState() {
        auto& registry = _engine.getECSRegistry();

        int aliveEnemies = 0;
        int deadEnemies = 0;
        
        for (auto it = _enemyEntities.begin(); it != _enemyEntities.end();) {
            if (registry.isEntityValid(*it)) {
                auto* health = registry.getComponent<ecs::Health>(*it);
                if (health && health->alive) {
                    aliveEnemies++;
                    ++it;
                } else {
                    
                    deadEnemies++;
                    auto* enemyComp = registry.getComponent<ecs::Enemy>(*it);
                    if (enemyComp) {
                        switch (enemyComp->type) {
                            case ecs::EnemyType::BASIC: _basicKills++; break;
                            case ecs::EnemyType::ZIGZAG:
                            case ecs::EnemyType::WAVE: _waveZigzagKills++; break;
                            default: break;
                        }
                    }
                    
                    it = _enemyEntities.erase(it);
                }
            } else {
                
                deadEnemies++;
                it = _enemyEntities.erase(it);
            }
        }
        
        _kills += deadEnemies;
        
        if (_versusMode && deadEnemies > 0 && _versusSystem) {
            auto* playerComponent = registry.getComponent<ecs::Player>(_playerId);
            if (playerComponent) {
                for (int i = 0; i < deadEnemies; i++) {
                    _versusSystem->registerKill(registry, playerComponent->playerId);
                }
            }
        }

        if (_audioManager && deadEnemies > 0 && _kills % 3 == 0) {
            _audioManager->playSound("enemy_explosion");
        }

        auto* playerHealth = registry.getComponent<ecs::Health>(_playerId);
        if (playerHealth && !playerHealth->alive) {
            std::cout << "Game Over! Final Score: " << _kills << " kills" << std::endl;
            _running = false;
            return;
        }

        checkLevelProgression();

        int minEnemies = 18 + _currentLevel * 4; 
        int maxEnemies = 25 + _currentLevel * 5; 
        
        if (aliveEnemies < minEnemies) {
            
            int enemiesToSpawn = minEnemies - aliveEnemies;
            for (int i = 0; i < enemiesToSpawn && aliveEnemies + i < maxEnemies; ++i) {
                spawnNewEnemy();
            }
        }
    }
    
    void checkLevelProgression() {
        bool shouldAdvance = false;
        int killsNeeded = 0;
        
        if (_currentLevel == 1) {
            
            if (!_bossSpawned && _basicKills >= 15) {
                std::cout << "DEBUG: Spawning boss! Basic kills: " << _basicKills << ", Boss spawned: " << _bossSpawned << std::endl;
                spawnBoss();
                return;
            }

            if (!_bossSpawned && _basicKills >= 10) {
                std::cout << "DEBUG: Basic kills: " << _basicKills << "/15, Boss spawned: " << _bossSpawned << std::endl;
            }

            if (_bossSpawned && _engine.getECSRegistry().isEntityValid(_bossId)) {
                auto* bossHealth = _engine.getECSRegistry().getComponent<ecs::Health>(_bossId);
                if (bossHealth && !bossHealth->alive) {
                    std::cout << "Dobkeratops defeated! Advancing to Level 2!" << std::endl;
                    _bossSpawned = false;
                    _background.setScrollSpeed(50.0f); 
                    _kills = 0; 

                    if (_audioManager) {
                        _audioManager->playSound("level_transition");
                    }
                    
                    advanceToNextLevel();
                    return;
                }
            }
        } else if (_currentLevel == 2) {
            
            if (!_bossSpawned && _kills >= 25) {
                std::cout << "Level 2 Boss spawning! Kills: " << _kills << std::endl;
                spawnLevel2Boss();
                return;
            }

            if (_bossSpawned && _engine.getECSRegistry().isEntityValid(_bossId)) {
                auto* bossHealth = _engine.getECSRegistry().getComponent<ecs::Health>(_bossId);
                if (bossHealth && !bossHealth->alive) {
                    std::cout << "Level 2 Boss defeated! Advancing to Level 3!" << std::endl;
                    _bossSpawned = false;
                    _kills = 0; 

                    if (_audioManager) {
                        _audioManager->playSound("level_transition");
                    }
                    
                    advanceToNextLevel();
                    return;
                }
            }
        } else if (_currentLevel == 3) {
            
            if (!_bossSpawned && _kills >= 35) {
                std::cout << "Level 3 Boss spawning! Kills: " << _kills << std::endl;
                spawnLevel3Boss();
                return;
            }

            if (_bossSpawned && _engine.getECSRegistry().isEntityValid(_bossId)) {
                auto* bossHealth = _engine.getECSRegistry().getComponent<ecs::Health>(_bossId);
                if (bossHealth && !bossHealth->alive) {
                    std::cout << "Level 3 Boss defeated! VICTORY!" << std::endl;
                    _bossSpawned = false;

                    if (_audioManager) {
                        _audioManager->playSound("boss_intro"); 
                    }

                    return;
                }
            }
        }
        
        (void)shouldAdvance; (void)killsNeeded;
    }
    
    void advanceToNextLevel() {
        _currentLevel++;
        std::cout << "Level " << _currentLevel << " reached!" << std::endl;

        for (auto entityId : _enemyEntities) {
            if (_engine.getECSRegistry().isEntityValid(entityId)) {
                _engine.getECSRegistry().markForDestruction(entityId);
            }
        }
        _enemyEntities.clear();

        std::string backgroundPath;
        switch (_currentLevel) {
            case 2:
                backgroundPath = "assets/textures/back2.jpeg"; 
                break;
            case 3:
                backgroundPath = "assets/textures/map.jpg"; 
                break;
            default:
                backgroundPath = "assets/textures/back1.jpg"; 
                break;
        }
        
        if (!_background.initialize(backgroundPath, 1024.0f, 768.0f)) {
            std::cerr << "Warning: Could not load background for level " << _currentLevel << std::endl;
        }

        if (_audioManager) {
            _audioManager->stopMusic();
            std::string musicPath;
            switch (_currentLevel) {
                case 2:
                    musicPath = "assets/music/gulag.ogg";
                    break;
                case 3:
                    musicPath = "assets/music/game-background-sound-342336.ogg";
                    break;
                default:
                    musicPath = "assets/music/game-background-sound-342336.ogg";
                    break;
            }
            if (_audioManager->loadMusic(musicPath)) {
                _audioManager->playMusic(true);
            }
        }

        _enemySpawnTimer = 0.0f;

        _basicKills = 0;
        _waveZigzagKills = 0;

        std::cout << "Level " << _currentLevel << " activated with new enemy types!" << std::endl;
        std::cout << "Spawn timer reset, kills reset for level " << _currentLevel << std::endl;

        if (_audioManager) {
            _audioManager->playSound("level_transition");
        }

        int initialWaveSize = (_currentLevel == 1) ? 3 : (_currentLevel == 2) ? 4 : 5;
        std::cout << "Spawning initial wave of " << initialWaveSize << " enemies!" << std::endl;
        for (int i = 0; i < initialWaveSize; ++i) {
            spawnNewEnemy();
        }
    }
    
    void updateEnemySpawning(float deltaTime) {
        if (_bossSpawned) return; 
        
        _enemySpawnTimer += deltaTime;

        float currentInterval;
        switch (_currentLevel) {
            case 1: currentInterval = 0.25f; break;   
            case 2: currentInterval = 0.3f; break;    
            case 3: currentInterval = 0.2f; break;   
            default: currentInterval = 0.3f; break;    
        }
        if (currentInterval < 0.15f) currentInterval = 0.15f; 

        auto settings = _gameplayRules.getCurrentDifficultySettings();
        currentInterval = currentInterval / settings.enemySpawnRateMultiplier;
        
        if (_enemySpawnTimer >= currentInterval) {
            _enemySpawnTimer = 0.0f;

            int aliveEnemies = 0;
            for (auto entityId : _enemyEntities) {
                if (_engine.getECSRegistry().isEntityValid(entityId)) {
                    auto* health = _engine.getECSRegistry().getComponent<ecs::Health>(entityId);
                    if (health && health->alive) {
                        aliveEnemies++;
                    }
                }
            }

            int maxEnemies;
            if (_currentLevel == 2) {
                maxEnemies = 200; 
            } else {
                maxEnemies = 20 + (_currentLevel * 5); 
            }
            if (aliveEnemies < maxEnemies) {
                
                int waveSize = 1;
                if (rand() % 10 < 5) { 
                    waveSize = 2; 
                } else if (rand() % 10 < 3) { 
                    waveSize = 3; 
                } else if (rand() % 20 == 0) { 
                    waveSize = 4; 
                }
                
                for (int i = 0; i < waveSize && aliveEnemies + i < maxEnemies; ++i) {
                    spawnNewEnemy();
                }
            } else {
                
                if (aliveEnemies >= maxEnemies && _enemySpawnTimer >= currentInterval * 2.0f) {
                    
                    std::cout << "Level " << _currentLevel << " spawn paused: " << aliveEnemies 
                              << " enemies alive (max: " << maxEnemies << ")" << std::endl;
                }
            }
        }
    }
    
    void spawnRandomEnemy(ecs::EnemyType type, float speed) {
        
        ecs::SpawnSide side = static_cast<ecs::SpawnSide>(rand() % 3);
        float x, y;
        
        switch (side) {
            case ecs::SpawnSide::RIGHT:
                x = 1024.0f + (rand() % 500);
                y = 50.0f + (rand() % 668);
                break;
            case ecs::SpawnSide::TOP:
                x = 200.0f + (rand() % 624);
                y = -50.0f - (rand() % 200);
                break;
            case ecs::SpawnSide::BOTTOM:
                x = 200.0f + (rand() % 624);
                y = 768.0f + 50.0f + (rand() % 200);
                break;
        }
        
        int health;
        switch (type) {
            case ecs::EnemyType::BASIC:
                health = 2;
                break;
            case ecs::EnemyType::ZIGZAG:
            case ecs::EnemyType::WAVE:
                health = 3;
                break;
            case ecs::EnemyType::SHOOTER:
                health = 4; 
                break;
            case ecs::EnemyType::BIG_ENEMY:
                health = 8;
                break;
            default:
                health = 2;
                break;
        }
        
        createEnemyWithSprite(x, y, type, side, speed, health);
    }
    
    void spawnNewEnemy() {
        float speed = 120.0f + (_currentLevel - 1) * 40.0f;
        ecs::EnemyType type = ecs::EnemyType::BASIC;

        switch (_currentLevel) {
            case 1: {
                
                if (!_bossSpawned) {
                    int level1Choice = rand() % 10;
                    if (level1Choice < 8) {
                        type = ecs::EnemyType::BASIC;      
                    } else if (level1Choice < 9) {
                        type = ecs::EnemyType::ZIGZAG;     
                    } else {
                        type = ecs::EnemyType::WAVE;       
                    }
                } else {
                    
                    return;
                }
                break;
            }
                
            case 2: {
                
                int level2Choice = rand() % 10;
                if (level2Choice < 4) {
                    type = ecs::EnemyType::BASIC;
                } else if (level2Choice < 7) {
                    type = ecs::EnemyType::ZIGZAG;
                } else {
                    type = ecs::EnemyType::SHOOTER;
                }
                break;
            }
                
            case 3: {
                
                int enemyChoice = rand() % 10;
                if (enemyChoice < 3) {
                    type = ecs::EnemyType::BASIC;      
                } else if (enemyChoice < 5) {
                    type = ecs::EnemyType::ZIGZAG;     
                } else if (enemyChoice < 7) {
                    type = ecs::EnemyType::WAVE;       
                } else if (enemyChoice < 9) {
                    type = ecs::EnemyType::SHOOTER;    
                } else {
                    type = ecs::EnemyType::BIG_ENEMY;  
                }
                break;
            }
                
            default: {
                
                int advancedChoice = rand() % 10;
                if (advancedChoice < 2) {
                    type = ecs::EnemyType::BASIC;      
                } else if (advancedChoice < 4) {
                    type = ecs::EnemyType::ZIGZAG;     
                } else if (advancedChoice < 6) {
                    type = ecs::EnemyType::WAVE;       
                } else if (advancedChoice < 8) {
                    type = ecs::EnemyType::SHOOTER;    
                } else {
                    type = ecs::EnemyType::BIG_ENEMY;  
                }
                break;
            }
        }
        
        spawnRandomEnemy(type, speed);
    }
    
    void spawnBoss() {
        if (_bossSpawned) return;
        std::cout << "BOSS BATTLE: Dobkeratops appears!" << std::endl;
        std::cout << "Shoot it 20 times with normal bullets OR 7 times with force pods to defeat it!" << std::endl;
        _background.setScrollSpeed(0.0f);

        if (_audioManager) {
            _audioManager->playSound("boss_intro");
        }

        auto& registry = _engine.getECSRegistry();
        _bossId = registry.createEntity();

        const float bossScale = 1.5f;
        
        const float bossWidth = 280.0f;  
        const float bossHeight = 220.0f; 
        
        const float bossX = 700.0f;
        const float bossY = 284.0f;
        ecs::Transform t{bossX - bossWidth/2.0f, bossY - bossHeight/2.0f, 0.0f, bossScale, bossScale, bossWidth, bossHeight};
        registry.addComponent<ecs::Transform>(_bossId, t);

        ecs::Velocity v{0.0f, 0.0f, 200.0f};
        registry.addComponent<ecs::Velocity>(_bossId, v);

        ecs::Health h{20, 20, true, false};
        registry.addComponent<ecs::Health>(_bossId, h);

        ecs::Enemy e{9999, ecs::EnemyType::BIG_ENEMY, ecs::SpawnSide::RIGHT, 0.0f};
        e.shouldRespawn = false; 
        registry.addComponent<ecs::Enemy>(_bossId, e);

        ecs::Boss boss(ecs::BossType::DOBKERATOPS, 20.0f);
        boss.basePosition = sf::Vector2f(bossX, bossY);
        registry.addComponent<ecs::Boss>(_bossId, boss);

        ecs::Sprite s;
        s.centerOrigin = true;
        s.active = true;
        s.visible = true;

        bool spriteLoaded = false;
        std::cout << "Loading boss sprite..." << std::endl;

        if (ecs::SpriteLoader::loadSpecialEnemySprites(s, "boss")) {
            if (s.frameCount > 0) {
                spriteLoaded = true;
                std::cout << "Successfully loaded boss sprite (grand.gif) - frameCount: " << s.frameCount << std::endl;
            } else {
                std::cerr << "SpriteLoader returned true but frameCount is 0!" << std::endl;
            }
        }

        if (!spriteLoaded) {
            std::cout << "Trying direct loadSingleFrame..." << std::endl;
            if (s.loadSingleFrame("assets/textures/big-Enemy/grand.gif")) {
                if (s.frameCount > 0) {
                    spriteLoaded = true;
                    s.setAnimationParams(0.2f, true);
                    std::cout << "Direct loadSingleFrame succeeded - frameCount: " << s.frameCount << std::endl;
                }
            }
        }

        if (!spriteLoaded) {
            std::cout << "Trying loadFromFiles with grand..." << std::endl;
            if (s.loadFromFiles("assets/textures/big-Enemy/grand", ".gif", 1)) {
                if (s.frameCount > 0) {
                    spriteLoaded = true;
                    s.setAnimationParams(0.2f, true);
                    std::cout << "loadFromFiles succeeded - frameCount: " << s.frameCount << std::endl;
                }
            }
        }
        
        if (!spriteLoaded || s.frameCount == 0) {
            std::cerr << "Could not load any sprite for boss! frameCount: " << s.frameCount << std::endl;
            std::cerr << "   This will cause the boss to appear as a white rectangle." << std::endl;
        }

        if (s.frameCount > 0 && s.frames.size() > 0) {
            s.sprite.setTexture(s.frames[0], true); 
            
            if (s.centerOrigin) {
                sf::FloatRect bounds = s.sprite.getLocalBounds();
                s.sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
            }
            
            s.sprite.setColor(sf::Color::White);
        }

        const float spriteScale = 1.5f;
        s.setScale(spriteScale, spriteScale);

        s.scaleX = spriteScale;
        s.scaleY = spriteScale;

        const sf::Texture* tex = s.sprite.getTexture();
        bool hasTexture = (tex != nullptr && tex->getSize().x > 0 && tex->getSize().y > 0);
        std::cout << "Boss sprite final state - frameCount: " << s.frameCount 
                  << ", active: " << s.active 
                  << ", visible: " << s.visible
                  << ", texture attached: " << (hasTexture ? "YES" : "NO");
        if (hasTexture) {
            std::cout << " (" << tex->getSize().x << "x" << tex->getSize().y << ")";
        }
        std::cout << std::endl;
        
        registry.addComponent<ecs::Sprite>(_bossId, s);

        _bossSpawned = true;

        if (_musicManager && _stateManager.getCurrentState() == AppState::PLAYING) {
            _musicManager->setContext(MusicContext::BOSS);
            _musicManager->playContextMusic();
        }

        std::cout << "Clearing all enemies for boss battle..." << std::endl;
        for (auto entityId : _enemyEntities) {
            if (_engine.getECSRegistry().isEntityValid(entityId) && entityId != _bossId) {
                _engine.getECSRegistry().markForDestruction(entityId);
            }
        }
        _enemyEntities.clear();
        _enemyEntities.push_back(_bossId);
        
        std::cout << "Boss spawned successfully with ID: " << _bossId << std::endl;
    }
    
    void spawnLevel2Boss() {
        if (_bossSpawned) return;
        std::cout << "BOSS BATTLE: Big Ship appears!" << std::endl;
        std::cout << "Prepare for missile barrages, laser sweeps, and ram attacks!" << std::endl;
        _background.setScrollSpeed(0.0f);

        if (_audioManager) {
            _audioManager->playSound("boss_intro");
        }

        auto& registry = _engine.getECSRegistry();
        _bossId = registry.createEntity();

        ecs::Transform t{700.0f, 284.0f, 0.0f, 2.5f, 2.5f, 300.0f, 200.0f};
        registry.addComponent<ecs::Transform>(_bossId, t);

        ecs::Velocity v{0.0f, 0.0f, 200.0f};
        registry.addComponent<ecs::Velocity>(_bossId, v);

        ecs::Health h{25, 25, true, false};
        registry.addComponent<ecs::Health>(_bossId, h);

        ecs::Enemy e{9999, ecs::EnemyType::BIG_ENEMY, ecs::SpawnSide::RIGHT, 0.0f};
        e.shouldRespawn = false;
        registry.addComponent<ecs::Enemy>(_bossId, e);

        ecs::Boss boss(ecs::BossType::BIG_SHIP, 25.0f);
        
        boss.phase1Attacks = {ecs::AttackPattern::MISSILE_BARRAGE, ecs::AttackPattern::LASER_SWEEP};
        boss.phase2Attacks = {ecs::AttackPattern::MISSILE_BARRAGE, ecs::AttackPattern::RAM_ATTACK, ecs::AttackPattern::LASER_SWEEP};
        boss.phase3Attacks = {ecs::AttackPattern::RAM_ATTACK, ecs::AttackPattern::MISSILE_BARRAGE, ecs::AttackPattern::LASER_SWEEP};
        
        boss.basePosition = sf::Vector2f(700.0f, 284.0f);
        registry.addComponent<ecs::Boss>(_bossId, boss);

        ecs::Sprite s;
        s.centerOrigin = true;
        s.active = true;
        s.visible = true;
        
        bool spriteLoaded = false;
        if (ecs::SpriteLoader::loadSpecialEnemySprites(s, "boss")) {
            if (s.frameCount > 0) {
                spriteLoaded = true;
            }
        }
        
        if (!spriteLoaded) {
            if (s.loadSingleFrame("assets/textures/big-Enemy/grand.gif")) {
                if (s.frameCount > 0) {
                    spriteLoaded = true;
                    s.setAnimationParams(0.2f, true);
                }
            }
        }
        
        if (spriteLoaded && s.frameCount > 0 && s.frames.size() > 0) {
            s.sprite.setTexture(s.frames[0], true);
            if (s.centerOrigin) {
                sf::FloatRect bounds = s.sprite.getLocalBounds();
                s.sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
            }
            s.sprite.setColor(sf::Color::White);
        }
        
        s.setScale(2.5f, 2.5f);
        s.scaleX = 2.5f;
        s.scaleY = 2.5f;
        
        registry.addComponent<ecs::Sprite>(_bossId, s);

        _bossSpawned = true;

        if (_musicManager && _stateManager.getCurrentState() == AppState::PLAYING) {
            _musicManager->setContext(MusicContext::BOSS);
            _musicManager->playContextMusic();
        }

        std::cout << "Clearing all enemies for Big Ship boss battle..." << std::endl;
        for (auto entityId : _enemyEntities) {
            if (_engine.getECSRegistry().isEntityValid(entityId) && entityId != _bossId) {
                _engine.getECSRegistry().markForDestruction(entityId);
            }
        }
        _enemyEntities.clear();
        _enemyEntities.push_back(_bossId);
        
        std::cout << "Big Ship Boss spawned successfully with attack patterns!" << std::endl;
    }
    
    void spawnLevel3Boss() {
        if (_bossSpawned) return;
        std::cout << "BOSS BATTLE: Hive Queen appears!" << std::endl;
        std::cout << "Final battle - Defeat her to win!" << std::endl;
        _background.setScrollSpeed(0.0f);

        if (_audioManager) {
            _audioManager->playSound("boss_intro");
        }

        auto& registry = _engine.getECSRegistry();
        _bossId = registry.createEntity();

        ecs::Transform t{700.0f, 284.0f, 0.0f, 2.5f, 2.5f, 300.0f, 200.0f};
        registry.addComponent<ecs::Transform>(_bossId, t);

        ecs::Velocity v{0.0f, 0.0f, 0.0f};
        registry.addComponent<ecs::Velocity>(_bossId, v);

        ecs::Health h{30, 30, true, false};
        registry.addComponent<ecs::Health>(_bossId, h);

        ecs::Enemy e{9999, ecs::EnemyType::BIG_ENEMY, ecs::SpawnSide::RIGHT, 0.0f};
        e.shouldRespawn = false;
        registry.addComponent<ecs::Enemy>(_bossId, e);

        ecs::Sprite s;
        s.centerOrigin = true;
        s.active = true;
        s.visible = true;

        bool spriteLoaded = false;
        if (ecs::SpriteLoader::loadSpecialEnemySprites(s, "boss")) {
            if (s.frameCount > 0) {
                spriteLoaded = true;
                std::cout << "Successfully loaded boss sprite - frameCount: " << s.frameCount << std::endl;
            }
        }
        
        if (!spriteLoaded) {
            if (s.loadSingleFrame("assets/textures/big-Enemy/grand.gif")) {
                if (s.frameCount > 0) {
                    spriteLoaded = true;
                    s.setAnimationParams(0.2f, true);
                }
            }
        }
        
        if (!spriteLoaded || s.frameCount == 0) {
            std::cerr << "Could not load sprite for Level 3 boss!" << std::endl;
        }
        
        if (s.frameCount > 0 && s.frames.size() > 0) {
            s.sprite.setTexture(s.frames[0], true);
            if (s.centerOrigin) {
                sf::FloatRect bounds = s.sprite.getLocalBounds();
                s.sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
            }
            s.sprite.setColor(sf::Color::White);
        }
        
        s.setScale(2.5f, 2.5f);
        s.scaleX = 2.5f;
        s.scaleY = 2.5f;
        
        registry.addComponent<ecs::Sprite>(_bossId, s);

        _bossSpawned = true;

        if (_musicManager && _stateManager.getCurrentState() == AppState::PLAYING) {
            _musicManager->setContext(MusicContext::BOSS);
            _musicManager->playContextMusic();
        }

        std::cout << "Clearing all enemies for final boss battle..." << std::endl;
        for (auto entityId : _enemyEntities) {
            if (_engine.getECSRegistry().isEntityValid(entityId) && entityId != _bossId) {
                _engine.getECSRegistry().markForDestruction(entityId);
            }
        }
        _enemyEntities.clear();
        _enemyEntities.push_back(_bossId);
        
        std::cout << "Level 3 Boss spawned successfully!" << std::endl;
    }
    
    void render() {
        _window.clear(sf::Color::Black);
        
        switch (_stateManager.getCurrentState()) {
            case AppState::MAIN_MENU:
                _mainMenu->draw();
                break;
                
            case AppState::ROOM_MENU:
                if (_roomMenu) {
                    _roomMenu->draw();
                }
                break;
                
            case AppState::TUTORIAL:
                _tutorialMenu->draw();
                break;
                
            case AppState::SETTINGS_MENU:
                _settingsMenu->draw();
                break;
                
            case AppState::PLAYING:
                renderGame();
                break;
                
            case AppState::GAME_OVER:
                
                if (_versusMode && _versusResultsScreen) {
                    _versusResultsScreen->draw();
                }
                break;
                
            default:
                break;
        }
        
        _window.display();
    }
    
    void renderGame() {
        if (_gameInitialized) {
            renderECS();
            renderUI();
        }
    }
    
    void renderECS() {
        auto& registry = _engine.getECSRegistry();

        _background.draw(_window);

        registry.forEach<ecs::Transform, ecs::Sprite>([&](ecs::EntityId id, auto components) {
            auto [transform, sprite] = components;
            if (transform && sprite) {
                auto* health = registry.getComponent<ecs::Health>(id);
                if (!health || health->alive) {

                    if (sprite->centerOrigin) {
                        float centerX = transform->x + transform->width / 2.0f;
                        float centerY = transform->y + transform->height / 2.0f;
                        sprite->setPosition(centerX, centerY);
                    } else {
                        sprite->setPosition(transform->x, transform->y);
                    }

                    sprite->setScale(transform->scaleX, transform->scaleY);

                    bool hasValidTexture = (sprite->frameCount > 0);
                    bool isActive = sprite->active;
                    bool isVisible = sprite->visible;

                    if (hasValidTexture && sprite->frameCount > 0) {
                        
                        const sf::Texture* currentTexture = sprite->sprite.getTexture();
                        bool textureAttached = (currentTexture != nullptr);

                        if (!textureAttached && sprite->frames.size() > 0) {
                            sprite->sprite.setTexture(sprite->frames[0], true);
                            
                            if (sprite->centerOrigin) {
                                sf::FloatRect bounds = sprite->sprite.getLocalBounds();
                                sprite->sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
                            }
                        } else if (textureAttached) {
                            
                            if (currentTexture->getSize().x == 0 || currentTexture->getSize().y == 0) {
                                
                                if (sprite->frames.size() > 0) {
                                    sprite->sprite.setTexture(sprite->frames[0], true);
                                }
                            }
                        }
                    }

                    bool isRemotePlayer = false;
                    auto* player = registry.getComponent<ecs::Player>(id);
                    if (player && id != _playerId) {
                        
                        for (const auto& pair : _remotePlayersMap) {
                            if (pair.second == id) {
                                isRemotePlayer = true;
                                break;
                            }
                        }
                    }

                    if (hasValidTexture && isActive && isVisible) {
                        
                        const sf::Texture* tex = sprite->sprite.getTexture();
                        if (tex != nullptr && tex->getSize().x > 0 && tex->getSize().y > 0) {
                            
                            if (isRemotePlayer && _blurShaderLoaded) {
                                
                                sf::Vector2u texSize = tex->getSize();
                                _blurShader.setUniform("texture", sf::Shader::CurrentTexture);
                                _blurShader.setUniform("textureSize", sf::Vector2f(static_cast<float>(texSize.x), static_cast<float>(texSize.y)));
                                _window.draw(sprite->sprite, &_blurShader);
                            } else {
                                
                                _window.draw(sprite->sprite);
                            }
                        } else {
                            
                            if (sprite->frameCount > 0 && sprite->frames.size() > 0) {
                                sprite->sprite.setTexture(sprite->frames[0], true);
                                if (sprite->centerOrigin) {
                                    sf::FloatRect bounds = sprite->sprite.getLocalBounds();
                                    sprite->sprite.setOrigin(bounds.width / 2.0f, bounds.height / 2.0f);
                                }
                                
                                const sf::Texture* retryTex = sprite->sprite.getTexture();
                                if (retryTex != nullptr && retryTex->getSize().x > 0) {
                                    _window.draw(sprite->sprite);
                                }
                            }
                        }
                    } else {
                        
                        sf::RectangleShape rect(sf::Vector2f(transform->width, transform->height));
                        rect.setPosition(transform->x - transform->width/2, transform->y - transform->height/2);

                        auto* bullet = registry.getComponent<ecs::Bullet>(id);
                        auto* enemy = registry.getComponent<ecs::Enemy>(id);
                        auto* player = registry.getComponent<ecs::Player>(id);
                        
                        if (bullet) {
                            if (bullet->isPlayerBullet) {
                                rect.setFillColor(bullet->type == ecs::BulletType::SPECIAL ? 
                                    sf::Color::Yellow : sf::Color::Cyan);
                            } else {
                                rect.setFillColor(sf::Color::Red);
                            }
                        } else if (enemy) {
                            rect.setFillColor(sf::Color::Magenta);
                        } else if (player) {
                            rect.setFillColor(sf::Color::Green);
                        } else {
                            rect.setFillColor(sf::Color::White);
                        }
                        
                        _window.draw(rect);
                    }
                }
            }
        });

        if (registry.isEntityValid(_playerId)) {
            auto* health = registry.getComponent<ecs::Health>(_playerId);
            if (health) {
                renderHealthBar(*health);
            }
        }

        if (_bossSpawned && registry.isEntityValid(_bossId)) {
            auto* bossHealth = registry.getComponent<ecs::Health>(_bossId);
            auto* boss = registry.getComponent<ecs::Boss>(_bossId);
            if (bossHealth && boss) {
                renderBossHealthBar(*bossHealth, *boss);
            }
        }
    }
    
    void renderHealthBar(const ecs::Health& health) {
        float hp = static_cast<float>(health.current);
        float maxHp = static_cast<float>(health.maximum);
        float ratio = (maxHp > 0.0f) ? (hp / maxHp) : 0.0f;

        const float barWidth = 200.0f;
        const float barHeight = 16.0f;
        const float x = 10.0f;
        const float y = 40.0f;

        sf::RectangleShape back(sf::Vector2f(barWidth, barHeight));
        back.setFillColor(sf::Color(50, 50, 50));
        back.setPosition(x, y);
        _window.draw(back);

        sf::RectangleShape front(sf::Vector2f(barWidth * ratio, barHeight));
        front.setFillColor(sf::Color(200, 50, 50));
        front.setPosition(x, y);
        _window.draw(front);

        sf::RectangleShape border(sf::Vector2f(barWidth, barHeight));
        border.setFillColor(sf::Color::Transparent);
        border.setOutlineColor(sf::Color::White);
        border.setOutlineThickness(1.0f);
        border.setPosition(x, y);
        _window.draw(border);
    }
    
    void renderBossHealthBar(const ecs::Health& health, const ecs::Boss& boss) {
        float hp = static_cast<float>(health.current);
        float maxHp = static_cast<float>(health.maximum);
        float ratio = (maxHp > 0.0f) ? (hp / maxHp) : 0.0f;

        const float barWidth = 300.0f; 
        const float barHeight = 24.0f; 
        const float margin = 20.0f;
        const float x = _window.getSize().x - barWidth - margin; 
        const float y = margin;

        sf::RectangleShape back(sf::Vector2f(barWidth, barHeight));
        back.setFillColor(sf::Color(80, 20, 20));
        back.setPosition(x, y);
        _window.draw(back);

        sf::Color healthColor;
        if (boss.currentPhase == ecs::BossPhase::PHASE_3) {
            healthColor = sf::Color(255, 50, 50); 
        } else if (boss.currentPhase == ecs::BossPhase::PHASE_2) {
            healthColor = sf::Color(255, 150, 50); 
        } else {
            healthColor = sf::Color(200, 100, 50); 
        }
        
        sf::RectangleShape front(sf::Vector2f(barWidth * ratio, barHeight));
        front.setFillColor(healthColor);
        front.setPosition(x, y);
        _window.draw(front);

        sf::RectangleShape border(sf::Vector2f(barWidth, barHeight));
        border.setFillColor(sf::Color::Transparent);
        border.setOutlineColor(sf::Color::White);
        border.setOutlineThickness(2.0f);
        border.setPosition(x, y);
        _window.draw(border);

        sf::Text bossLabel;
        bossLabel.setFont(_font);
        bossLabel.setString("BOSS " + std::to_string(static_cast<int>(health.current)) + "/" + std::to_string(static_cast<int>(maxHp)));
        bossLabel.setCharacterSize(16);
        bossLabel.setFillColor(sf::Color::White);
        bossLabel.setStyle(sf::Text::Bold);
        bossLabel.setPosition(x + 5, y + 2);
        _window.draw(bossLabel);

        std::string phaseText;
        switch (boss.currentPhase) {
            case ecs::BossPhase::PHASE_1:
                phaseText = "PHASE 1";
                break;
            case ecs::BossPhase::PHASE_2:
                phaseText = "PHASE 2";
                break;
            case ecs::BossPhase::PHASE_3:
                phaseText = "PHASE 3 - RAGE!";
                break;
        }
        sf::Text phaseLabel;
        phaseLabel.setFont(_font);
        phaseLabel.setString(phaseText);
        phaseLabel.setCharacterSize(14);
        phaseLabel.setFillColor(sf::Color(255, 255, 100));
        
        float phaseTextWidth = phaseLabel.getLocalBounds().width;
        phaseLabel.setPosition(x + barWidth - phaseTextWidth - 5, y + barHeight + 2);
        _window.draw(phaseLabel);
    }
    
    void renderUI() {
        if (_versusMode && _versusHUD) {
            _versusHUD->render(_window);
            return;
        }

        sf::Text levelText;
        levelText.setFont(_font);
        levelText.setString("Level: " + std::to_string(_currentLevel));
        levelText.setCharacterSize(16);
        levelText.setFillColor(sf::Color::White);
        levelText.setPosition(10, 70);
        _window.draw(levelText);

        sf::Text killsText;
        killsText.setFont(_font);
        killsText.setString("Kills: " + std::to_string(_kills));
        killsText.setCharacterSize(16);
        killsText.setFillColor(sf::Color::White);
        killsText.setPosition(10, 90);
        _window.draw(killsText);

        if (_currentLevel == 1 && !_bossSpawned) {
            sf::Text progressText;
            progressText.setFont(_font);
            progressText.setString("Basic Kills: " + std::to_string(_basicKills) + "/15 (Boss will appear)");
            progressText.setCharacterSize(14);
            progressText.setFillColor(sf::Color::Yellow);
            progressText.setPosition(10, 110);
            _window.draw(progressText);
        }

        sf::Text controlsText;
        controlsText.setFont(_font);
        controlsText.setString("WASD/Arrows: Move | Space: Shoot | Ctrl/Shift: Special | ESC: Quit");
        controlsText.setCharacterSize(14);
        controlsText.setFillColor(sf::Color::White);
        controlsText.setPosition(10, 10);
        _window.draw(controlsText);

        auto& registry = _engine.getECSRegistry();
        sf::Text entityCount;
        entityCount.setFont(_font);
        entityCount.setString("Entities: " + std::to_string(registry.getEntityCount()));
        entityCount.setCharacterSize(12);
        entityCount.setFillColor(sf::Color::Yellow);
        entityCount.setPosition(10, 110);
        _window.draw(entityCount);
    }
    
    void processNetworkMessages() {
        if (!_network || !_connectedToServer) return;
        
        std::vector<uint8_t> data;
        while (_network->receiveData(data)) {
            if (data.size() < sizeof(MessageHeader)) continue;
            
            MessageHeader header;
            memcpy(&header, data.data(), sizeof(MessageHeader));

            if (header.type == MSG_CONNECT_ACK) {
                if (data.size() >= sizeof(MessageHeader) + sizeof(uint32_t)) {
                    uint32_t playerId;
                    memcpy(&playerId, data.data() + sizeof(MessageHeader), sizeof(uint32_t));
                    _network->setPlayerId(playerId);
                    std::cout << "[Client] Received player ID from server: " << playerId << std::endl;
                }
                continue;
            }

            if (header.type == MSG_ENTITY_SPAWN) {
                if (data.size() >= sizeof(MessageHeader) + sizeof(uint32_t) + sizeof(uint8_t) + sizeof(float) * 2) {
                    size_t offset = sizeof(MessageHeader);
                    uint32_t serverEntityId;
                    uint8_t entityType;
                    float x, y;
                    
                    memcpy(&serverEntityId, data.data() + offset, sizeof(uint32_t)); offset += sizeof(uint32_t);
                    memcpy(&entityType, data.data() + offset, sizeof(uint8_t)); offset += sizeof(uint8_t);
                    memcpy(&x, data.data() + offset, sizeof(float)); offset += sizeof(float);
                    memcpy(&y, data.data() + offset, sizeof(float)); offset += sizeof(float);

                    if (entityType == 2 && _serverEntityMap.find(serverEntityId) == _serverEntityMap.end()) {
                        std::cout << "[Client] Received enemy spawn from server: ID=" << serverEntityId 
                                  << " at (" << x << "," << y << ")" << std::endl;
                        ecs::EntityId localEntityId = createEnemyWithSprite(x, y, ecs::EnemyType::BASIC, 
                                                                           ecs::SpawnSide::RIGHT, 120.0f, 2);
                        _serverEntityMap[serverEntityId] = localEntityId;
                        _enemyEntities.push_back(localEntityId);
                        std::cout << "[Client] Created local enemy entity #" << localEntityId 
                                  << " for server enemy #" << serverEntityId << std::endl;
                    }
                    
                    else if (entityType == 3 && _serverEntityMap.find(serverEntityId) == _serverEntityMap.end()) {

                    }
                }
                continue;
            }

            if (header.type == MSG_ENTITY_DESTROY) {
                if (data.size() >= sizeof(MessageHeader) + sizeof(uint32_t)) {
                    uint32_t serverEntityId;
                    memcpy(&serverEntityId, data.data() + sizeof(MessageHeader), sizeof(uint32_t));
                    
                    if (_serverEntityMap.find(serverEntityId) != _serverEntityMap.end()) {
                        ecs::EntityId localId = _serverEntityMap[serverEntityId];
                        auto& registry = _engine.getECSRegistry();
                        if (registry.isEntityValid(localId)) {
                            registry.markForDestruction(localId);
                            std::cout << "[Client] Destroying entity from server: " << serverEntityId << std::endl;
                        }
                        _serverEntityMap.erase(serverEntityId);
                    }
                }
                continue;
            }

            if (header.type == MSG_GAME_STATE_UPDATE) {
                if (data.size() < sizeof(MessageHeader) + sizeof(uint32_t) + sizeof(uint16_t)) continue;
                
                size_t offset = sizeof(MessageHeader);
                uint32_t tick;
                uint16_t entityCount;
                memcpy(&tick, data.data() + offset, sizeof(uint32_t)); offset += sizeof(uint32_t);
                memcpy(&entityCount, data.data() + offset, sizeof(uint16_t)); offset += sizeof(uint16_t);
                
                auto& registry = _engine.getECSRegistry();

                static int updateCount = 0;
                if ((++updateCount % 20) == 0) {
                    std::cout << "[Client] Game state update #" << updateCount 
                              << " - entities: " << entityCount << std::endl;
                }

                for (uint16_t i = 0; i < entityCount && offset + sizeof(uint32_t) + sizeof(uint8_t) + sizeof(float) * 2 <= data.size(); ++i) {
                    uint32_t serverEntityId;
                    uint8_t entityType;
                    float x, y;
                    
                    memcpy(&serverEntityId, data.data() + offset, sizeof(uint32_t)); offset += sizeof(uint32_t);
                    memcpy(&entityType, data.data() + offset, sizeof(uint8_t)); offset += sizeof(uint8_t);
                    memcpy(&x, data.data() + offset, sizeof(float)); offset += sizeof(float);
                    memcpy(&y, data.data() + offset, sizeof(float)); offset += sizeof(float);

                    if (entityType == 1) { 
                        
                        uint32_t localPlayerId = _network ? _network->getPlayerId() : 0;

                        if (serverEntityId == localPlayerId) {
                            continue;
                        }

                        if (_remotePlayersMap.find(serverEntityId) != _remotePlayersMap.end()) {
                            
                            ecs::EntityId localId = _remotePlayersMap[serverEntityId];
                            auto* transform = registry.getComponent<ecs::Transform>(localId);
                            if (transform) {
                                transform->x = x;
                                transform->y = y;
                            }
                        } else {
                            
                            std::cout << "[Client] Spawning remote player from game state: serverID=" 
                                      << serverEntityId << " at (" << x << "," << y << ")" << std::endl;
                            createRemotePlayerWithSprite(x, y, serverEntityId);
                        }
                    }
                    
                    else if (entityType == 2) { 
                        if (_serverEntityMap.find(serverEntityId) != _serverEntityMap.end()) {
                            ecs::EntityId localId = _serverEntityMap[serverEntityId];
                            auto* transform = registry.getComponent<ecs::Transform>(localId);
                            if (transform) {
                                transform->x = x;
                                transform->y = y;
                            }
                        } else {
                            
                            std::cout << "[Client] Spawning missing enemy from game state: serverID=" 
                                      << serverEntityId << " at (" << x << "," << y << ")" << std::endl;
                            ecs::EntityId localEntityId = createEnemyWithSprite(x, y, ecs::EnemyType::BASIC, 
                                                                               ecs::SpawnSide::RIGHT, 120.0f, 2);
                            _serverEntityMap[serverEntityId] = localEntityId;
                            _enemyEntities.push_back(localEntityId);
                            std::cout << "[Client] Created local enemy entity #" << localEntityId 
                                      << " for server enemy #" << serverEntityId << std::endl;
                        }
                    }
                }
                continue;
            }
        }
    }
};

int main() {
    try {
        ECSRTypeClient client;
        client.run();
        
        std::cout << "ECS R-Type client terminated successfully!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}