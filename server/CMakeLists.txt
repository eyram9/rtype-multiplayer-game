cmake_minimum_required(VERSION 3.10)
project(rtype_server)

add_executable(rtype_server
    src/main.cpp
    src/GameServer.cpp
)

target_include_directories(rtype_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/engine/include
)

target_link_libraries(rtype_server PRIVATE 
    engine
    pthread
)
