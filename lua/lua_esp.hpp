#pragma once
#include "core/types.hpp"
#include <string>

namespace nl::lua {

class EspApi {
public:
    static EspApi& Instance();
    void Register();
    int AddElement(const std::string& name, const std::string& callback);
    bool RemoveElement(int id);
    void SetPosition(int id, const Vec2& position);
    void SetSize(int id, const Vec2& size);
    void SetVisible(int id, bool visible);
    void SetColor(int id, Color color);
};

} // namespace nl::lua
