#include "menu/widgets.hpp"
#include "imgui.h"

namespace nl::menu {

Widgets& Widgets::Instance() {
    static Widgets widgets;
    return widgets;
}

namespace {
void PushDarkStyle() {
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(32, 32, 32, 255));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(40, 40, 40, 255));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(40, 40, 40, 255));
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(56, 56, 56, 255));
    ImGui::PushStyleColor(ImGuiCol_CheckMark, IM_COL32(115, 195, 35, 255));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, IM_COL32(235, 235, 235, 255));
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, IM_COL32(255, 255, 255, 255));
    ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(24, 24, 24, 255));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.f);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.f);
}
void PopDarkStyle() {
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(8);
}
} // namespace

bool Widgets::Checkbox(const char* label, bool* value) {
    if (!value) return false;
    PushDarkStyle();
    const bool changed = ImGui::Checkbox(label, value);
    PopDarkStyle();
    return changed;
}

bool Widgets::SliderFloat(const char* label, float* value, float min, float max, const char* format) {
    if (!value) return false;
    PushDarkStyle();
    const bool changed = ImGui::SliderFloat(label, value, min, max, format ? format : "%.2f");
    PopDarkStyle();
    return changed;
}

bool Widgets::SliderInt(const char* label, int* value, int min, int max) {
    if (!value) return false;
    PushDarkStyle();
    const bool changed = ImGui::SliderInt(label, value, min, max);
    PopDarkStyle();
    return changed;
}

bool Widgets::Combo(const char* label, int* value, const char* const* items, int count) {
    if (!value || !items || count <= 0) return false;
    PushDarkStyle();
    const bool changed = ImGui::Combo(label, value, items, count);
    PopDarkStyle();
    return changed;
}

bool Widgets::ColorPicker(const char* label, Color* value) {
    if (!value) return false;
    float f[4] = {value->r / 255.f, value->g / 255.f, value->b / 255.f, value->a / 255.f};
    PushDarkStyle();
    const bool changed = ImGui::ColorEdit4(label, f);
    PopDarkStyle();
    if (changed) {
        value->r = static_cast<uint8_t>(f[0] * 255.f);
        value->g = static_cast<uint8_t>(f[1] * 255.f);
        value->b = static_cast<uint8_t>(f[2] * 255.f);
        value->a = static_cast<uint8_t>(f[3] * 255.f);
    }
    return changed;
}

bool Widgets::Keybind(const char* label, int* key, int* mode) {
    (void)mode;
    if (!key) return false;
    PushDarkStyle();
    ImGui::Text("%s", label ? label : "");
    ImGui::SameLine();
    char buf[32];
    std::snprintf(buf, sizeof(buf), "[ %d ]", *key);
    const bool changed = ImGui::Button(buf);
    PopDarkStyle();
    return changed;
}

bool Widgets::MultiSelect(const char* label, std::vector<int>* selected, const char* const* items, int count) {
    (void)label;
    (void)selected;
    (void)items;
    (void)count;
    return false;
}

bool Widgets::TextInput(const char* label, std::string* value) {
    if (!value) return false;
    char buf[256];
    std::snprintf(buf, sizeof(buf), "%s", value->c_str());
    PushDarkStyle();
    const bool changed = ImGui::InputText(label ? label : "##text", buf, sizeof(buf));
    PopDarkStyle();
    if (changed) *value = buf;
    return changed;
}

bool Widgets::Button(const char* label) {
    PushDarkStyle();
    const bool pressed = ImGui::Button(label ? label : "");
    PopDarkStyle();
    return pressed;
}

bool Widgets::Tab(const char* label, bool selected) {
    PushDarkStyle();
    const bool pressed = ImGui::Selectable(label ? label : "", selected);
    PopDarkStyle();
    return pressed;
}

bool Widgets::SubTab(const char* label, bool selected) {
    return Tab(label, selected);
}

void Widgets::Separator() {
    ImGui::Separator();
}

void Widgets::Tooltip(const char* text) {
    if (text && ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", text);
    }
}

void Widgets::Text(const char* text) {
    ImGui::Text("%s", text ? text : "");
}

} // namespace nl::menu
