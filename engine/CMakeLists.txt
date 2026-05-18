# add_library(engine STATIC
#     src/Engine.cpp
#     src/Entity.cpp
#     src/Enemy.cpp
#     src/Projectile.cpp
# )

# target_include_directories(engine PUBLIC
#     ${CMAKE_CURRENT_SOURCE_DIR}/include
# )
find_package(SFML REQUIRED COMPONENTS system)
find_package(jsoncpp REQUIRED)

add_library(engine STATIC
    src/Collision.cpp
    src/Engine.cpp
    src/ResourceManager.cpp
    src/Network.cpp
    src/Animation.cpp
    src/GUIConfig.cpp
    src/LevelConfig.cpp
    src/LevelManager.cpp
    src/ecs/components/HUD.cpp
    src/ecs/systems/MovementSystem.cpp
    src/ecs/systems/CollisionSystem.cpp
)

target_include_directories(engine PUBLIC 
    include
)

target_link_libraries(engine PUBLIC 
    sfml-graphics
    sfml-window
    sfml-system
    sfml-network
    jsoncpp_lib
)
