#include "menu/widgets.hpp"

namespace nl::menu {

Widgets& Widgets::Instance() {
    static Widgets widgets;
    return widgets;
}

bool Widgets::Checkbox(const char* label, bool* value) { (void)label; (void)value; return false; }
bool Widgets::SliderFloat(const char* label, float* value, float min, float max, const char* format) {
    (void)label; (void)value; (void)min; (void)max; (void)format; return false;
}
bool Widgets::SliderInt(const char* label, int* value, int min, int max) {
    (void)label; (void)value; (void)min; (void)max; return false;
}
bool Widgets::Combo(const char* label, int* value, const char* const* items, int count) {
    (void)label; (void)value; (void)items; (void)count; return false;
}
bool Widgets::ColorPicker(const char* label, Color* value) { (void)label; (void)value; return false; }
bool Widgets::Keybind(const char* label, int* key, int* mode) { (void)label; (void)key; (void)mode; return false; }
bool Widgets::MultiSelect(const char* label, std::vector<int>* selected, const char* const* items, int count) {
    (void)label; (void)selected; (void)items; (void)count; return false;
}
bool Widgets::TextInput(const char* label, std::string* value) { (void)label; (void)value; return false; }
bool Widgets::Button(const char* label) { (void)label; return false; }
bool Widgets::Tab(const char* label, bool selected) { (void)label; (void)selected; return false; }
bool Widgets::SubTab(const char* label, bool selected) { (void)label; (void)selected; return false; }
void Widgets::Separator() {}
void Widgets::Tooltip(const char* text) { (void)text; }
void Widgets::Text(const char* text) { (void)text; }

} // namespace nl::menu
