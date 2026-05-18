#include "GUIConfig.hpp"
#include <fstream>
#include <iostream>
#include <json/json.h>
#include <SFML/Graphics.hpp>

sf::Color parseColor(const Json::Value& value);
sf::Vector2f parseVector2f(const Json::Value& value);
GUIElementType parseElementType(const std::string& type);
std::string colorToString(const sf::Color& color);
std::string vector2fToString(const sf::Vector2f& vec);
std::string elementTypeToString(GUIElementType type);

std::shared_ptr<GUIConfig> GUIConfig::loadFromFile(const std::string& filepath) {
    auto config = std::make_shared<GUIConfig>();
    
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Failed to open GUI config file: " << filepath << std::endl;
        return nullptr;
    }
    
    Json::Value root;
    Json::CharReaderBuilder builder;
    std::string errors;
    
    if (!Json::parseFromStream(builder, file, &root, &errors)) {
        std::cerr << "JSON parsing error in " << filepath << ": " << errors << std::endl;
        return nullptr;
    }
    
    try {
        
        config->version = root.get("version", "1.0").asString();

        const Json::Value& theme = root["theme"];
        config->theme.name = theme.get("name", "default").asString();
        config->theme.primaryColor = parseColor(theme["primaryColor"]);
        config->theme.secondaryColor = parseColor(theme["secondaryColor"]);
        config->theme.accentColor = parseColor(theme["accentColor"]);
        config->theme.textColor = parseColor(theme["textColor"]);
        config->theme.fontFamily = theme.get("fontFamily", "Breaking Road.ttf").asString();
        config->theme.defaultFontSize = theme.get("defaultFontSize", 24).asInt();

        const Json::Value& customColors = theme["customColors"];
        for (const auto& key : customColors.getMemberNames()) {
            config->theme.customColors[key] = parseColor(customColors[key]);
        }

        const Json::Value& menus = root["menus"];
        for (const auto& menuValue : menus) {
            MenuConfig menu;
            menu.id = menuValue.get("id", "").asString();
            menu.name = menuValue.get("name", "").asString();
            menu.backgroundTexture = menuValue.get("backgroundTexture", "").asString();
            menu.backgroundColor = parseColor(menuValue["backgroundColor"]);
            menu.scriptFile = menuValue.get("scriptFile", "").asString();

            const Json::Value& elements = menuValue["elements"];
            for (const auto& elementValue : elements) {
                GUIElementConfig element;
                element.id = elementValue.get("id", "").asString();
                element.type = parseElementType(elementValue.get("type", "button").asString());
                element.position = parseVector2f(elementValue["position"]);
                element.size = parseVector2f(elementValue["size"]);
                element.text = elementValue.get("text", "").asString();
                element.texture = elementValue.get("texture", "").asString();
                element.backgroundColor = parseColor(elementValue["backgroundColor"]);
                element.textColor = parseColor(elementValue["textColor"]);
                element.hoverColor = parseColor(elementValue["hoverColor"]);
                element.fontSize = elementValue.get("fontSize", config->theme.defaultFontSize).asInt();
                element.visible = elementValue.get("visible", true).asBool();
                element.enabled = elementValue.get("enabled", true).asBool();
                element.scriptFile = elementValue.get("scriptFile", "").asString();

                const Json::Value& customProps = elementValue["customProperties"];
                for (const auto& key : customProps.getMemberNames()) {
                    element.customProperties[key] = customProps[key].asString();
                }
                
                menu.elements.push_back(element);
            }
            
            config->menus.push_back(menu);
        }

        const Json::Value& globalScripts = root["globalScripts"];
        for (const auto& key : globalScripts.getMemberNames()) {
            config->globalScripts[key] = globalScripts[key].asString();
        }
        
        std::cout << "GUI config loaded successfully from " << filepath << std::endl;
        return config;
        
    } catch (const std::exception& e) {
        std::cerr << "Error parsing GUI config: " << e.what() << std::endl;
        return nullptr;
    }
}

void GUIConfig::saveToFile(const std::string& filepath) const {
    Json::Value root;
    
    root["version"] = version;

    Json::Value theme;
    theme["name"] = this->theme.name;
    theme["primaryColor"] = colorToString(this->theme.primaryColor);
    theme["secondaryColor"] = colorToString(this->theme.secondaryColor);
    theme["accentColor"] = colorToString(this->theme.accentColor);
    theme["textColor"] = colorToString(this->theme.textColor);
    theme["fontFamily"] = this->theme.fontFamily;
    theme["defaultFontSize"] = this->theme.defaultFontSize;
    
    Json::Value customColors;
    for (const auto& pair : this->theme.customColors) {
        customColors[pair.first] = colorToString(pair.second);
    }
    theme["customColors"] = customColors;
    root["theme"] = theme;

    Json::Value menus(Json::arrayValue);
    for (const auto& menu : this->menus) {
        Json::Value menuValue;
        menuValue["id"] = menu.id;
        menuValue["name"] = menu.name;
        menuValue["backgroundTexture"] = menu.backgroundTexture;
        menuValue["backgroundColor"] = colorToString(menu.backgroundColor);
        menuValue["scriptFile"] = menu.scriptFile;
        
        Json::Value elements(Json::arrayValue);
        for (const auto& element : menu.elements) {
            Json::Value elementValue;
            elementValue["id"] = element.id;
            elementValue["type"] = elementTypeToString(element.type);
            elementValue["position"] = vector2fToString(element.position);
            elementValue["size"] = vector2fToString(element.size);
            elementValue["text"] = element.text;
            elementValue["texture"] = element.texture;
            elementValue["backgroundColor"] = colorToString(element.backgroundColor);
            elementValue["textColor"] = colorToString(element.textColor);
            elementValue["hoverColor"] = colorToString(element.hoverColor);
            elementValue["fontSize"] = element.fontSize;
            elementValue["visible"] = element.visible;
            elementValue["enabled"] = element.enabled;
            elementValue["scriptFile"] = element.scriptFile;
            
            Json::Value customProps;
            for (const auto& pair : element.customProperties) {
                customProps[pair.first] = pair.second;
            }
            elementValue["customProperties"] = customProps;
            
            elements.append(elementValue);
        }
        menuValue["elements"] = elements;
        menus.append(menuValue);
    }
    root["menus"] = menus;

    Json::Value globalScripts;
    for (const auto& pair : this->globalScripts) {
        globalScripts[pair.first] = pair.second;
    }
    root["globalScripts"] = globalScripts;

    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Failed to create GUI config file: " << filepath << std::endl;
        return;
    }
    
    Json::StreamWriterBuilder builder;
    builder["indentation"] = "  ";
    std::unique_ptr<Json::StreamWriter> writer(builder.newStreamWriter());
    writer->write(root, &file);
    
    std::cout << "GUI config saved successfully to " << filepath << std::endl;
}

bool GUIConfig::isValid() const {
    return getValidationErrors().empty();
}

std::vector<std::string> GUIConfig::getValidationErrors() const {
    std::vector<std::string> errors;
    
    if (version.empty()) {
        errors.push_back("Version is required");
    }
    
    if (theme.name.empty()) {
        errors.push_back("Theme name is required");
    }
    
    for (const auto& menu : menus) {
        if (menu.id.empty()) {
            errors.push_back("Menu ID is required");
        }
        
        for (const auto& element : menu.elements) {
            if (element.id.empty()) {
                errors.push_back("Element ID is required in menu: " + menu.id);
            }
        }
    }
    
    return errors;
}

sf::Color parseColor(const Json::Value& value) {
    if (value.isString()) {
        std::string colorStr = value.asString();
        if (colorStr.length() == 7 && colorStr[0] == '#') {
            int r = std::stoi(colorStr.substr(1, 2), nullptr, 16);
            int g = std::stoi(colorStr.substr(3, 2), nullptr, 16);
            int b = std::stoi(colorStr.substr(5, 2), nullptr, 16);
            return sf::Color(r, g, b);
        }
    } else if (value.isArray() && value.size() >= 3) {
        int r = value[0].asInt();
        int g = value[1].asInt();
        int b = value[2].asInt();
        int a = value.size() > 3 ? value[3].asInt() : 255;
        return sf::Color(r, g, b, a);
    }
    return sf::Color::White;
}

sf::Vector2f parseVector2f(const Json::Value& value) {
    if (value.isArray() && value.size() >= 2) {
        return sf::Vector2f(value[0].asFloat(), value[1].asFloat());
    }
    return sf::Vector2f(0, 0);
}

GUIElementType parseElementType(const std::string& type) {
    if (type == "button") return GUIElementType::BUTTON;
    if (type == "label") return GUIElementType::LABEL;
    if (type == "panel") return GUIElementType::PANEL;
    if (type == "image") return GUIElementType::IMAGE;
    if (type == "progress_bar") return GUIElementType::PROGRESS_BAR;
    if (type == "slider") return GUIElementType::SLIDER;
    return GUIElementType::BUTTON;
}

std::string colorToString(const sf::Color& color) {
    char buffer[8];
    snprintf(buffer, sizeof(buffer), "#%02X%02X%02X", color.r, color.g, color.b);
    return std::string(buffer);
}

std::string vector2fToString(const sf::Vector2f& vec) {
    return "[" + std::to_string(vec.x) + ", " + std::to_string(vec.y) + "]";
}

std::string elementTypeToString(GUIElementType type) {
    switch (type) {
        case GUIElementType::BUTTON: return "button";
        case GUIElementType::LABEL: return "label";
        case GUIElementType::PANEL: return "panel";
        case GUIElementType::IMAGE: return "image";
        case GUIElementType::PROGRESS_BAR: return "progress_bar";
        case GUIElementType::SLIDER: return "slider";
        default: return "button";
    }
}
