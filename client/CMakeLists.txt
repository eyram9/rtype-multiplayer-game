find_package(SFML REQUIRED COMPONENTS graphics audio window system)

add_executable(rtype_client
    src/main.cpp
    src/ScrollingBackground.cpp
    src/AudioManager.cpp
    src/MusicManager.cpp
    src/MainMenu.cpp
    src/RoomMenu.cpp
    src/TutorialMenu.cpp
    src/SettingsMenu.cpp
    ../engine/src/ecs/systems/CollisionSystem.cpp
    ../engine/src/ecs/systems/EnemyMovementSystem.cpp
    ../engine/src/ecs/systems/MovementSystem.cpp
    ../engine/src/ecs/systems/AnimationSystem.cpp
    ../engine/src/ecs/systems/BossSystem.cpp
)

target_include_directories(rtype_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/engine/include
    ${CMAKE_SOURCE_DIR}/gui/include
)

target_link_libraries(rtype_client PRIVATE 
    engine 
    gui
    sfml-graphics
    sfml-audio
    sfml-window
    sfml-system
)
