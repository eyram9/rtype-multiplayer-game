#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <memory>

class Button;
class Menu;

enum class GUIElementType {
    BUTTON,
    LABEL,
    PANEL,
    IMAGE,
    PROGRESS_BAR,
    SLIDER
};

struct GUIElementConfig {
    std::string id;
    GUIElementType type;
    sf::Vector2f position;
    sf::Vector2f size;
    std::string text;
    std::string texture;
    sf::Color backgroundColor;
    sf::Color textColor;
    sf::Color hoverColor;
    int fontSize;
    bool visible;
    bool enabled;

    std::map<std::string, std::string> customProperties;
    std::string scriptFile; 
};

struct MenuConfig {
    std::string id;
    std::string name;
    std::string backgroundTexture;
    sf::Color backgroundColor;
    std::vector<GUIElementConfig> elements;
    std::string scriptFile; 
};

struct GUITheme {
    std::string name;
    sf::Color primaryColor;
    sf::Color secondaryColor;
    sf::Color accentColor;
    sf::Color textColor;
    std::string fontFamily;
    int defaultFontSize;
    std::map<std::string, sf::Color> customColors;
};

struct GUIConfig {
    std::string version;
    GUITheme theme;
    std::vector<MenuConfig> menus;
    std::map<std::string, std::string> globalScripts;

    static std::shared_ptr<GUIConfig> loadFromFile(const std::string& filepath);
    void saveToFile(const std::string& filepath) const;

    bool isValid() const;
    std::vector<std::string> getValidationErrors() const;
};
