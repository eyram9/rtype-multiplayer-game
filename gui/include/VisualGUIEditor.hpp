#pragma once
#include <SFML/Graphics.hpp>
#include "GUIConfig.hpp"
#include "DynamicGUIManager.hpp"
#include <memory>
#include <string>

class VisualGUIEditor {
public:
    VisualGUIEditor(sf::RenderWindow& window);
    ~VisualGUIEditor();

    void run();
    void update(float deltaTime);
    void handleEvent(const sf::Event& event);
    void render();

    bool loadProject(const std::string& configPath);
    void saveProject(const std::string& configPath);
    void newProject();

    void createNewMenu(const std::string& menuId);
    void deleteMenu(const std::string& menuId);
    void selectMenu(const std::string& menuId);

    void addElement(const std::string& elementId, GUIElementType type);
    void deleteElement(const std::string& elementId);
    void selectElement(const std::string& elementId);
    void duplicateElement(const std::string& elementId);

    void setElementProperty(const std::string& elementId, const std::string& property, const std::string& value);
    void setElementPosition(const std::string& elementId, float x, float y);
    void setElementSize(const std::string& elementId, float width, float height);
    void setElementText(const std::string& elementId, const std::string& text);
    void setElementColor(const std::string& elementId, const sf::Color& color);

    void setTheme(const GUITheme& theme);
    void createNewTheme(const std::string& themeName);
    void applyThemeToAll();

    void previewMenu(const std::string& menuId);
    void testMenu(const std::string& menuId);
    void exitPreview();

private:
    
    sf::RenderWindow& _window;
    std::shared_ptr<GUIConfig> _config;
    std::unique_ptr<DynamicGUIManager> _guiManager;

    enum class EditorMode {
        DESIGN,
        PREVIEW,
        TEST
    };
    EditorMode _currentMode;
    
    std::string _selectedMenuId;
    std::string _selectedElementId;
    bool _dragging;
    sf::Vector2f _dragOffset;

    sf::Font _editorFont;
    sf::Text _statusText;
    sf::RectangleShape _toolbar;
    sf::RectangleShape _propertiesPanel;
    sf::RectangleShape _elementListPanel;

    std::vector<std::unique_ptr<sf::RectangleShape>> _toolbarButtons;
    std::vector<std::unique_ptr<sf::Text>> _toolbarLabels;

    std::map<std::string, std::string> _elementProperties;
    std::map<std::string, sf::Color> _elementColors;

    void initializeEditorUI();
    void setupToolbar();
    void setupPropertiesPanel();
    void setupElementListPanel();
    
    void renderEditorUI();
    void renderToolbar();
    void renderPropertiesPanel();
    void renderElementListPanel();
    void renderGrid();
    void renderSelection();
    
    void handleToolbarClick(sf::Vector2f mousePos);
    void handleElementClick(sf::Vector2f mousePos);
    void handleDrag(sf::Vector2f mousePos);
    
    void updateElementList();
    void updatePropertiesPanel();

    void exportToJSON(const std::string& filepath);
    void importFromJSON(const std::string& filepath);

    bool validateProject();
    std::vector<std::string> getValidationErrors();
};
