#pragma once
#include "core/types.hpp"
#include <string>
#include <vector>

namespace nl::menu {

class Widgets {
public:
    static Widgets& Instance();
    bool Checkbox(const char* label, bool* value);
    bool SliderFloat(const char* label, float* value, float min, float max, const char* format = "%.2f");
    bool SliderInt(const char* label, int* value, int min, int max);
    bool Combo(const char* label, int* value, const char* const* items, int count);
    bool ColorPicker(const char* label, Color* value);
    bool Keybind(const char* label, int* key, int* mode);
    bool MultiSelect(const char* label, std::vector<int>* selected, const char* const* items, int count);
    bool TextInput(const char* label, std::string* value);
    bool Button(const char* label);
    bool Tab(const char* label, bool selected);
    bool SubTab(const char* label, bool selected);
    void Separator();
    void Tooltip(const char* text);
    void Text(const char* text);
};

} // namespace nl::menu
