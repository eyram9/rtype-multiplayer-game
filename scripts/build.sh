#!/bin/bash

# R-Type Build Script
set -e

echo "Building R-Type..."

# Create build directory
mkdir -p build
cd build

# Install dependencies with Conan
echo "Installing dependencies..."
conan install .. --build=missing

# Configure with CMake
echo "Configuring project..."
cmake .. -DCMAKE_BUILD_TYPE=Release -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake

# Build the project
echo "Building project..."
cmake --build . --config Release

echo "Build completed successfully!"
echo "Executables are in the build/ directory"
