cmake_minimum_required(VERSION 3.16)
project(rtype)

set(CMAKE_CXX_STANDARD 20)

# Include custom cmake modules
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)

# Conan integration (optional) - support both Conan 1.x and 2.x
if(EXISTS ${CMAKE_BINARY_DIR}/conan_paths.cmake)
    include(${CMAKE_BINARY_DIR}/conan_paths.cmake)
elseif(EXISTS ${CMAKE_BINARY_DIR}/conan_toolchain.cmake)
    include(${CMAKE_BINARY_DIR}/conan_toolchain.cmake)
endif()

# Core components
add_subdirectory(engine)
add_subdirectory(server)
add_subdirectory(client)
add_subdirectory(gui)
add_subdirectory(tests)
