#pragma once
#include "GUIConfig.hpp"
#include "ResourceManager.hpp"
#include <SFML/Graphics.hpp>
#include <memory>
#include <unordered_map>
#include <functional>

class Button;
class Label;
class Panel;
class Image;
class ProgressBar;
class Slider;

class GUIElement {
public:
    virtual ~GUIElement() = default;
    virtual void update(float deltaTime) = 0;
    virtual void handleEvent(const sf::Event& event, const sf::RenderWindow& window) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual void setPosition(const sf::Vector2f& position) = 0;
    virtual void setSize(const sf::Vector2f& size) = 0;
    virtual void setVisible(bool visible) = 0;
    virtual void setEnabled(bool enabled) = 0;
    virtual bool isVisible() const = 0;
    virtual bool isEnabled() const = 0;
    virtual std::string getId() const = 0;
};

class DynamicGUIManager {
public:
    DynamicGUIManager(sf::RenderWindow& window);
    ~DynamicGUIManager();

    bool loadGUIConfig(const std::string& configPath);
    void reloadGUIConfig();
    void saveGUIConfig(const std::string& configPath);

    void showMenu(const std::string& menuId);
    void hideMenu(const std::string& menuId);
    void hideAllMenus();
    std::string getCurrentMenu() const { return _currentMenuId; }

    GUIElement* getElement(const std::string& elementId);
    void updateElement(const std::string& elementId, const GUIElementConfig& config);
    void addElement(const std::string& menuId, const GUIElementConfig& config);
    void removeElement(const std::string& elementId);

    void handleEvent(const sf::Event& event);
    void update(float deltaTime);
    void render();

    void setElementCallback(const std::string& elementId, const std::function<void()>& callback);
    void setMenuCallback(const std::string& menuId, const std::function<void()>& callback);

    void setTheme(const GUITheme& theme);
    void applyThemeToAllElements();

    void executeScript(const std::string& scriptName);
    void setScriptCallback(const std::string& scriptName, const std::function<void()>& callback);

private:
    
    sf::RenderWindow& _window;
    std::shared_ptr<GUIConfig> _config;
    ResourceManager<sf::Texture> _textureManager;
    ResourceManager<sf::Font> _fontManager;

    std::unordered_map<std::string, std::vector<std::unique_ptr<GUIElement>>> _menus;
    std::unordered_map<std::string, std::unique_ptr<GUIElement>> _elementsById;
    std::string _currentMenuId;

    std::unordered_map<std::string, std::function<void()>> _elementCallbacks;
    std::unordered_map<std::string, std::function<void()>> _menuCallbacks;
    std::unordered_map<std::string, std::function<void()>> _scriptCallbacks;

    std::unique_ptr<GUIElement> createElement(const GUIElementConfig& config);
    void setupElement(GUIElement* element, const GUIElementConfig& config);
    void loadResources();
    void applyThemeToElement(GUIElement* element, const GUIElementConfig& config);

    void initializeScripting();
    void executeLuaScript(const std::string& scriptPath);
    void registerLuaFunctions();
};
