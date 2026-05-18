#pragma once
#include <lua.hpp>
#include <string>
#include <memory>
#include <unordered_map>
#include <functional>
#include <SFML/Graphics.hpp>

class DynamicGUIManager;
class GUIElement;

class LuaGUIScriptManager {
public:
    LuaGUIScriptManager(DynamicGUIManager* guiManager);
    ~LuaGUIScriptManager();

    bool loadScript(const std::string& scriptPath);
    bool executeScript(const std::string& scriptName);
    bool executeString(const std::string& luaCode);

    void showMenu(const std::string& menuId);
    void hideMenu(const std::string& menuId);
    void setElementText(const std::string& elementId, const std::string& text);
    void setElementVisible(const std::string& elementId, bool visible);
    void setElementEnabled(const std::string& elementId, bool enabled);
    void setElementPosition(const std::string& elementId, float x, float y);
    void setElementSize(const std::string& elementId, float width, float height);
    void setElementColor(const std::string& elementId, float r, float g, float b, float a);

    void startGame();
    void pauseGame();
    void resumeGame();
    void exitGame();
    void openSettings();
    void playSound(const std::string& soundFile);
    void playMusic(const std::string& musicFile);
    void stopMusic();

    bool isKeyPressed(const std::string& keyName);
    bool isMouseButtonPressed(const std::string& buttonName);
    float getMouseX();
    float getMouseY();

    void animateElement(const std::string& elementId, const std::string& animationType, float duration);
    void fadeInElement(const std::string& elementId, float duration);
    void fadeOutElement(const std::string& elementId, float duration);
    void slideElement(const std::string& elementId, float targetX, float targetY, float duration);

    void registerCallback(const std::string& callbackName, const std::function<void()>& callback);
    void triggerCallback(const std::string& callbackName);

    std::string getLastError() const { return _lastError; }
    void clearError() { _lastError.clear(); }

private:
    lua_State* _luaState;
    DynamicGUIManager* _guiManager;
    std::string _lastError;
    std::unordered_map<std::string, std::function<void()>> _callbacks;

    void registerLuaFunctions();
    void registerGUIFunctions();
    void registerGameFunctions();
    void registerInputFunctions();
    void registerAnimationFunctions();

    void reportLuaError(const std::string& operation);
    std::string luaTypeToString(int type);

    static int lua_showMenu(lua_State* L);
    static int lua_hideMenu(lua_State* L);
    static int lua_setElementText(lua_State* L);
    static int lua_setElementVisible(lua_State* L);
    static int lua_setElementEnabled(lua_State* L);
    static int lua_setElementPosition(lua_State* L);
    static int lua_setElementSize(lua_State* L);
    static int lua_setElementColor(lua_State* L);
    static int lua_startGame(lua_State* L);
    static int lua_pauseGame(lua_State* L);
    static int lua_resumeGame(lua_State* L);
    static int lua_exitGame(lua_State* L);
    static int lua_openSettings(lua_State* L);
    static int lua_playSound(lua_State* L);
    static int lua_playMusic(lua_State* L);
    static int lua_stopMusic(lua_State* L);
    static int lua_isKeyPressed(lua_State* L);
    static int lua_isMouseButtonPressed(lua_State* L);
    static int lua_getMouseX(lua_State* L);
    static int lua_getMouseY(lua_State* L);
    static int lua_animateElement(lua_State* L);
    static int lua_fadeInElement(lua_State* L);
    static int lua_fadeOutElement(lua_State* L);
    static int lua_slideElement(lua_State* L);
    static int lua_registerCallback(lua_State* L);
    static int lua_triggerCallback(lua_State* L);
};
