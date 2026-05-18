find_package(SFML REQUIRED COMPONENTS graphics window system)

add_library(gui STATIC
    src/GUI.cpp
    src/LevelEditor.cpp
    ${CMAKE_SOURCE_DIR}/client/src/components/Button.cpp
    ${CMAKE_SOURCE_DIR}/client/src/components/Menu.cpp
    src/components/Panel.cpp
)

target_include_directories(gui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/engine/include
    ${CMAKE_SOURCE_DIR}/client/include
)

target_link_libraries(gui PUBLIC 
    engine 
    sfml-graphics
    sfml-window
    sfml-system
)

# Level Editor executable
add_executable(level_editor
    src/main_level_editor.cpp
    src/LevelEditor.cpp
)

target_include_directories(level_editor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/engine/include
    ${CMAKE_SOURCE_DIR}/client/include
)

target_link_libraries(level_editor PRIVATE
    engine
    sfml-graphics
    sfml-window
    sfml-system
)
