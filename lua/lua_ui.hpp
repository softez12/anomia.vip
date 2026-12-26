#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::lua {

class Ui {
public:
    static Ui& Instance();
    void Register();
    float GetAlpha();
    Vec2 GetPosition();
    Vec2 GetSize();
    Vec2 GetCursorPosition();
    bool IsHovered();
    bool IsActive();
    void SetActive(bool active);
    void SetVisible(bool visible);
    void SetEnabled(bool enabled);
    void SetTooltip(const std::string& tooltip);
    void SetCallback(const std::string& callback);
    void SetColor(const std::string& key, Color color);
    Color GetColor(const std::string& key);
    void SetHotkey(int key, int mode);
    int GetHotkey();
};

} // namespace nl::lua
