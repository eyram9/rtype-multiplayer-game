#include "../include/LevelConfig.hpp"
#include <fstream>
#include <iostream>
#include <sstream>

std::shared_ptr<LevelConfig> LevelConfig::loadFromFile(const std::string& filepath) {
    auto config = std::make_shared<LevelConfig>();
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Failed to open level config: " << filepath << std::endl;
        return nullptr;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.find("\"name\":") != std::string::npos) {
            size_t start = line.find("\"", line.find(":") + 1) + 1;
            size_t end = line.find("\"", start);
            config->name = line.substr(start, end - start);
        }
        else if (line.find("\"backgroundTexture\":") != std::string::npos) {
            size_t start = line.find("\"", line.find(":") + 1) + 1;
            size_t end = line.find("\"", start);
            config->backgroundTexture = line.substr(start, end - start);
        }
        else if (line.find("\"backgroundMusic\":") != std::string::npos) {
            size_t start = line.find("\"", line.find(":") + 1) + 1;
            size_t end = line.find("\"", start);
            config->backgroundMusic = line.substr(start, end - start);
        }
        else if (line.find("\"duration\":") != std::string::npos) {
            size_t start = line.find(":") + 1;
            config->duration = std::stof(line.substr(start));
        }
    }
    
    return config;
}

void LevelConfig::saveToFile(const std::string& filepath) const {
    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Failed to save level config: " << filepath << std::endl;
        return;
    }
    
    file << "{\n";
    file << "  \"name\": \"" << name << "\",\n";
    file << "  \"backgroundTexture\": \"" << backgroundTexture << "\",\n";
    file << "  \"backgroundMusic\": \"" << backgroundMusic << "\",\n";
    file << "  \"duration\": " << duration << ",\n";
    file << "  \"enemies\": [\n";
    
    for (size_t i = 0; i < enemies.size(); ++i) {
        const auto& enemy = enemies[i];
        file << "    {\n";
        file << "      \"type\": \"" << enemy.type << "\",\n";
        file << "      \"spawnTime\": " << enemy.spawnTime << ",\n";
        file << "      \"position\": [" << enemy.position.x << ", " << enemy.position.y << "],\n";
        file << "      \"velocity\": [" << enemy.velocity.x << ", " << enemy.velocity.y << "],\n";
        file << "      \"health\": " << enemy.health << ",\n";
        file << "      \"movementPattern\": \"" << enemy.movementPattern << "\"\n";
        file << "    }" << (i < enemies.size() - 1 ? "," : "") << "\n";
    }
    
    file << "  ]\n";
    file << "}\n";
}