#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include "menu/menu.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/log.hpp"
#include "menu/binds.hpp"
#include "menu/inventory_scene.hpp"
#include "menu/localization.hpp"
#include "menu/themes.hpp"
#include "imgui.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>

namespace nl::menu {

namespace {

constexpr float kWindowW = 760.f;
constexpr float kWindowH = 584.f;
constexpr float kTopbarH = 40.f;
constexpr float kPadX = 20.f;
constexpr float kColW = 348.f;
constexpr float kColGap = 24.f;
constexpr float kRowH = 18.5f;
constexpr float kBodyTop = kTopbarH + 14.f;

// Screenshot palette.
constexpr ImU32 ColWindowBg = IM_COL32(20, 20, 20, 255);
constexpr ImU32 ColTopbar = IM_COL32(11, 11, 11, 255);
constexpr ImU32 ColBorder = IM_COL32(42, 42, 42, 255);
constexpr ImU32 ColText = IM_COL32(228, 228, 228, 255);
constexpr ImU32 ColTextDim = IM_COL32(128, 128, 128, 255);
constexpr ImU32 ColDisabled = IM_COL32(104, 104, 104, 255);
constexpr ImU32 ColCheckOn = IM_COL32(115, 195, 35, 255);
constexpr ImU32 ColCheckTick = IM_COL32(14, 20, 4, 255);
constexpr ImU32 ColCheckOffBg = IM_COL32(32, 32, 32, 255);
constexpr ImU32 ColCheckOffBorder = IM_COL32(68, 68, 68, 255);
constexpr ImU32 ColIconBg = IM_COL32(28, 28, 28, 255);
constexpr ImU32 ColIconBgHover = IM_COL32(38, 38, 38, 255);
constexpr ImU32 ColIconBorder = IM_COL32(54, 54, 54, 255);
constexpr ImU32 ColIconSelected = IM_COL32(255, 72, 44, 255);
constexpr ImU32 ColAccent = IM_COL32(115, 195, 35, 255);

ImU32 LerpColor(ImU32 a, ImU32 b, float t) {
    const int ar = (a >> 0) & 0xff, ag = (a >> 8) & 0xff, ab = (a >> 16) & 0xff;
    const int br = (b >> 0) & 0xff, bg = (b >> 8) & 0xff, bb = (b >> 16) & 0xff;
    const int r = static_cast<int>(ar + (br - ar) * t);
    const int g = static_cast<int>(ag + (bg - ag) * t);
    const int bl = static_cast<int>(ab + (bb - ab) * t);
    return IM_COL32(r, g, bl, 255);
}

ImU32 GradientAt(float t, const ImU32* stops, int count) {
    t = std::clamp(t, 0.f, 1.f);
    const float scaled = t * static_cast<float>(count - 1);
    const int i = std::min(static_cast<int>(scaled), count - 2);
    return LerpColor(stops[i], stops[i + 1], scaled - static_cast<float>(i));
}

struct RowState {
    ImDrawList* dl = nullptr;
    ImVec2 win{};
    float x = 0.f; // absolute column x
    float w = 0.f;
    float y = 0.f; // absolute cursor y
    float body_top = 0.f;
    float body_bottom = 0.f;
};

bool RowVisible(const RowState& s, float row_h) {
    return s.y + row_h > s.body_top && s.y < s.body_bottom;
}

bool Hovered(const ImVec2& min, const ImVec2& max) {
    const ImVec2 mouse = ImGui::GetIO().MousePos;
    return mouse.x >= min.x && mouse.x <= max.x && mouse.y >= min.y && mouse.y <= max.y;
}

void SectionHeader(RowState& s, const char* text) {
    s.y += 4.f;
    if (s.y < s.body_bottom) {
        s.dl->AddText(ImVec2(s.x, s.y), IM_COL32(255, 255, 255, 255), text);
    }
    s.y += 20.f;
}

std::string KeyName(int vk) {
    switch (vk) {
        case 0: return "";
        case VK_LBUTTON: return "LMB";
        case VK_RBUTTON: return "RMB";
        case VK_MBUTTON: return "MMB";
        case VK_XBUTTON1: return "X1";
        case VK_XBUTTON2: return "X2";
        case VK_BACK: return "Back";
        case VK_TAB: return "Tab";
        case VK_RETURN: return "Enter";
        case VK_SHIFT: return "Shift";
        case VK_CONTROL: return "Ctrl";
        case VK_MENU: return "Alt";
        case VK_CAPITAL: return "Caps";
        case VK_ESCAPE: return "Esc";
        case VK_SPACE: return "Space";
        case VK_PRIOR: return "PgUp";
        case VK_NEXT: return "PgDn";
        case VK_END: return "End";
        case VK_HOME: return "Home";
        case VK_LEFT: return "Left";
        case VK_UP: return "Up";
        case VK_RIGHT: return "Right";
        case VK_DOWN: return "Down";
        case VK_INSERT: return "Ins";
        case VK_DELETE: return "Del";
        case VK_OEM_1: return ";";
        case VK_OEM_PLUS: return "=";
        case VK_OEM_COMMA: return ",";
        case VK_OEM_MINUS: return "-";
        case VK_OEM_PERIOD: return ".";
        case VK_OEM_2: return "/";
        case VK_OEM_3: return "`";
        case VK_OEM_4: return "[";
        case VK_OEM_5: return "\\";
        case VK_OEM_6: return "]";
        case VK_OEM_7: return "'";
        default: break;
    }
    if (vk >= '0' && vk <= '9') return std::string(1, static_cast<char>(vk));
    if (vk >= 'A' && vk <= 'Z') return std::string(1, static_cast<char>(vk));
    if (vk >= VK_NUMPAD0 && vk <= VK_NUMPAD9) return "Num" + std::to_string(vk - VK_NUMPAD0);
    if (vk >= VK_F1 && vk <= VK_F12) return "F" + std::to_string(vk - VK_F1 + 1);
    char buf[16];
    std::snprintf(buf, sizeof(buf), "VK%d", vk);
    return buf;
}

std::string BindConfigKey(const char* feature_key) {
    return std::string(feature_key) + "_bind";
}


void SyncBindsToManager() {
    Binds::Instance().Clear();
    Binds::Instance().SyncFromConfig();
}

void DrawCheckboxGlyph(ImDrawList* dl, const ImVec2& pos, bool on, bool enabled) {
    const ImVec2 box_max(pos.x + 11.f, pos.y + 11.f);
    if (on && enabled) {
        dl->AddRectFilled(pos, box_max, ColCheckOn, 2.f);
        const ImVec2 pts[] = {{pos.x + 2.4f, pos.y + 6.0f}, {pos.x + 4.7f, pos.y + 8.3f}, {pos.x + 8.8f, pos.y + 3.1f}};
        dl->AddPolyline(pts, 3, ColCheckTick, false, 1.7f);
    } else if (on) {
        dl->AddRectFilled(pos, box_max, IM_COL32(52, 68, 34, 255), 2.f);
        dl->AddRect(pos, box_max, ColCheckOffBorder, 1.2f, 2.f);
    } else {
        dl->AddRectFilled(pos, box_max, enabled ? ColCheckOffBg : IM_COL32(24, 24, 24, 255), 2.f);
        dl->AddRect(pos, box_max, enabled ? ColCheckOffBorder : IM_COL32(48, 48, 48, 255), 1.2f, 2.f);
    }
}

// One checkbox row. `bind` adds the right-aligned "[ ]" slot, `color_key`
// adds the small color swatch on the right edge.
void CheckRow(Menu* menu, RowState& s, const char* label, const char* key, bool bind = false,
              const char* color_key = nullptr, bool enabled = true) {
    const float row_top = s.y;
    const ImVec2 row_min(s.x, row_top);
    const ImVec2 row_max(s.x + s.w, row_top + kRowH);

    if (RowVisible(s, kRowH) && Hovered(row_min, row_max) && enabled) {
        s.dl->AddRectFilled(row_min, row_max, IM_COL32(255, 255, 255, 10), 2.f);
    }

    bool clicked = false;
    if (RowVisible(s, kRowH) && enabled) {
        ImGui::PushID(key);
        ImGui::SetCursorScreenPos(row_min);
        clicked = ImGui::InvisibleButton("##check", ImVec2(s.w, kRowH));
        ImGui::PopID();
    }

    bool value = key ? Config::Instance().GetBoolRaw(key, false) : false;
    if (clicked && key) {
        value = !value;
        Config::Instance().SetBool(key, value);
    }

    if (RowVisible(s, kRowH)) {
        DrawCheckboxGlyph(s.dl, ImVec2(s.x, row_top + 3.5f), value, enabled);
        const ImU32 text_col = !enabled ? ColDisabled : ColText;
        s.dl->AddText(ImVec2(s.x + 18.f, row_top + 2.5f), text_col, label);
    }

    if (key) {
        // Every feature row can be bound. LMB captures a key, RMB cycles
        // the mode: hold -> toggle -> always. "*" marks toggle mode.
        const float bind_w = 72.f;
        const float bind_right = color_key ? (s.x + s.w - 24.f) : (s.x + s.w);
        const ImVec2 bind_min(bind_right - bind_w, row_top);
        const bool capturing = menu && menu->IsCapturingBind(key);
        if (RowVisible(s, kRowH)) {
            const Keybind kb = Config::Instance().GetKeybind(BindConfigKey(key));
            std::string text;
            if (capturing) {
                text = "[ ... ]";
            } else if (kb.mode == 2) {
                text = "[ ALWAYS ]";
            } else if (kb.key > 0) {
                text = "[ " + KeyName(kb.key) + (kb.mode == 1 ? "*" : "") + " ]";
            } else {
                text = "[ ]";
            }
            const ImVec2 ts = ImGui::CalcTextSize(text.c_str());
            ImU32 col = ColTextDim;
            if (capturing) {
                col = IM_COL32(255, 210, 50, 255);
            } else if (Binds::Instance().Active(key)) {
                col = IM_COL32(126, 211, 33, 255);
            }
            s.dl->AddText(ImVec2(bind_min.x + bind_w - ts.x, row_top + 2.5f), col, text.c_str());
        }
        if (RowVisible(s, kRowH) && menu) {
            ImGui::PushID(BindConfigKey(key).c_str());
            ImGui::SetCursorScreenPos(bind_min);
            if (ImGui::InvisibleButton("##bind", ImVec2(bind_w, kRowH))) {
                menu->StartBindCapture(key, static_cast<unsigned long>(GetTickCount()));
            }
            if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
                Keybind kb = Config::Instance().GetKeybind(BindConfigKey(key));
                kb.mode = (kb.mode + 1) % 3;
                Config::Instance().SetKeybind(BindConfigKey(key), kb);
                Binds::Instance().Set(key, kb.key, kb.mode);
            }
            ImGui::PopID();
        }
    }

    if (color_key) {
        const ImVec2 sw_min(s.x + s.w - 17.f, row_top + 4.5f);
        const ImVec2 sw_max(sw_min.x + 15.f, sw_min.y + 9.f);
        const Color c = Config::Instance().GetColor(color_key, Color{255, 255, 255, 255});
        if (RowVisible(s, kRowH)) {
            s.dl->AddRectFilled(sw_min, sw_max, IM_COL32(c.r, c.g, c.b, c.a), 1.f);
            s.dl->AddRect(sw_min, sw_max, IM_COL32(0, 0, 0, 90), 1.f, 1.f);
        }
        if (RowVisible(s, kRowH)) {
            ImGui::PushID(color_key);
            ImGui::SetCursorScreenPos(ImVec2(sw_min.x - 3.f, row_top));
            if (ImGui::InvisibleButton("##color", ImVec2(21.f, kRowH))) {
                ImGui::OpenPopup("##color_popup");
            }
            ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(24, 24, 24, 255));
            ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(52, 52, 52, 255));
            if (ImGui::BeginPopup("##color_popup")) {
                float f[4] = {c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f};
                if (ImGui::ColorPicker4("##picker", f)) {
                    Config::Instance().SetColor(color_key, Color{static_cast<uint8_t>(f[0] * 255.f),
                                                                 static_cast<uint8_t>(f[1] * 255.f),
                                                                 static_cast<uint8_t>(f[2] * 255.f),
                                                                 static_cast<uint8_t>(f[3] * 255.f)});
                }
                ImGui::EndPopup();
            }
            ImGui::PopStyleColor(2);
            ImGui::PopID();
        }
    }

    s.y += kRowH;
}

void ColorRow(RowState& s, const char* label, const char* color_key) {
    // Label + swatch only (the feature itself is toggled by its own checkbox).
    const float row_top = s.y;
    const ImVec2 sw_min(s.x + s.w - 17.f, row_top + 4.5f);
    const ImVec2 sw_max(sw_min.x + 15.f, sw_min.y + 9.f);
    const Color c = Config::Instance().GetColor(color_key, Color{255, 255, 255, 255});
    if (RowVisible(s, kRowH)) {
        s.dl->AddText(ImVec2(s.x + 18.f, row_top + 2.5f), ColText, label);
        s.dl->AddRectFilled(sw_min, sw_max, IM_COL32(c.r, c.g, c.b, c.a), 1.f);
        s.dl->AddRect(sw_min, sw_max, IM_COL32(0, 0, 0, 90), 1.f, 1.f);
    }
    if (RowVisible(s, kRowH)) {
        ImGui::PushID(color_key);
        ImGui::SetCursorScreenPos(ImVec2(sw_min.x - 3.f, row_top));
        if (ImGui::InvisibleButton("##color", ImVec2(21.f, kRowH))) {
            ImGui::OpenPopup("##color_popup");
        }
        ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(24, 24, 24, 255));
        ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(52, 52, 52, 255));
        if (ImGui::BeginPopup("##color_popup")) {
            float f[4] = {c.r / 255.f, c.g / 255.f, c.b / 255.f, c.a / 255.f};
            if (ImGui::ColorPicker4("##picker", f)) {
                Config::Instance().SetColor(color_key, Color{static_cast<uint8_t>(f[0] * 255.f),
                                                             static_cast<uint8_t>(f[1] * 255.f),
                                                             static_cast<uint8_t>(f[2] * 255.f),
                                                             static_cast<uint8_t>(f[3] * 255.f)});
            }
            ImGui::EndPopup();
        }
        ImGui::PopStyleColor(2);
        ImGui::PopID();
    }
    s.y += kRowH;
}

void SliderRowF(RowState& s, const char* label, const char* key, float min_v, float max_v, const char* fmt) {
    const float row_top = s.y;
    const float row_h = 30.f;
    float value = Config::Instance().GetFloat(key, min_v);
    const float track_y = row_top + 19.f;
    const ImVec2 track_min(s.x, track_y - 5.f);
    const ImVec2 track_max(s.x + s.w, track_y + 9.f);

    if (RowVisible(s, row_h)) {
        ImGui::PushID(key);
        ImGui::SetCursorScreenPos(track_min);
        ImGui::InvisibleButton("##slider", ImVec2(s.w, track_max.y - track_min.y));
        if (ImGui::IsItemActive() && ImGui::IsMouseDown(0)) {
            const float t = std::clamp((ImGui::GetIO().MousePos.x - s.x) / s.w, 0.f, 1.f);
            value = min_v + t * (max_v - min_v);
            Config::Instance().SetFloat(key, value);
        }
        ImGui::PopID();

        const float t = std::clamp((value - min_v) / (max_v - min_v), 0.f, 1.f);
        s.dl->AddText(ImVec2(s.x, row_top + 1.f), ColText, label);
        char buf[32];
        std::snprintf(buf, sizeof(buf), fmt, static_cast<double>(value));
        const ImVec2 ts = ImGui::CalcTextSize(buf);
        s.dl->AddText(ImVec2(s.x + s.w - ts.x, row_top + 1.f), ColTextDim, buf);

        s.dl->AddRectFilled(ImVec2(s.x, track_y), ImVec2(s.x + s.w, track_y + 4.f), IM_COL32(42, 42, 42, 255), 2.f);
        if (t > 0.f) {
            s.dl->AddRectFilled(ImVec2(s.x, track_y), ImVec2(s.x + t * s.w, track_y + 4.f), ColAccent, 2.f);
        }
        const ImVec2 knob(s.x + t * s.w, track_y + 2.f);
        s.dl->AddCircleFilled(knob, 5.f, IM_COL32(235, 235, 235, 255), 16);
        s.dl->AddCircle(knob, 5.f, IM_COL32(12, 12, 12, 255), 16, 1.2f);
    }
    s.y += row_h;
}

void SliderRowI(RowState& s, const char* label, const char* key, int min_v, int max_v) {
    const float row_top = s.y;
    const float row_h = 30.f;
    int value = Config::Instance().GetInt(key, min_v);
    const float track_y = row_top + 19.f;
    if (RowVisible(s, row_h)) {
        ImGui::PushID(key);
        ImGui::SetCursorScreenPos(ImVec2(s.x, track_y - 5.f));
        ImGui::InvisibleButton("##slider", ImVec2(s.w, 14.f));
        if (ImGui::IsItemActive() && ImGui::IsMouseDown(0)) {
            const float t = std::clamp((ImGui::GetIO().MousePos.x - s.x) / s.w, 0.f, 1.f);
            value = min_v + static_cast<int>(std::round(t * static_cast<float>(max_v - min_v)));
            Config::Instance().SetInt(key, value);
        }
        ImGui::PopID();

        const float t = max_v > min_v ? static_cast<float>(value - min_v) / static_cast<float>(max_v - min_v) : 0.f;
        s.dl->AddText(ImVec2(s.x, row_top + 1.f), ColText, label);
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%d", value);
        const ImVec2 ts = ImGui::CalcTextSize(buf);
        s.dl->AddText(ImVec2(s.x + s.w - ts.x, row_top + 1.f), ColTextDim, buf);
        s.dl->AddRectFilled(ImVec2(s.x, track_y), ImVec2(s.x + s.w, track_y + 4.f), IM_COL32(42, 42, 42, 255), 2.f);
        if (t > 0.f) {
            s.dl->AddRectFilled(ImVec2(s.x, track_y), ImVec2(s.x + t * s.w, track_y + 4.f), ColAccent, 2.f);
        }
        const ImVec2 knob(s.x + t * s.w, track_y + 2.f);
        s.dl->AddCircleFilled(knob, 5.f, IM_COL32(235, 235, 235, 255), 16);
        s.dl->AddCircle(knob, 5.f, IM_COL32(12, 12, 12, 255), 16, 1.2f);
    }
    s.y += row_h;
}

void ComboRow(RowState& s, const char* label, const char* key, const char* const* items, int count) {
    const float row_top = s.y;
    const float row_h = 22.f;
    const float box_w = 140.f;
    const ImVec2 box_min(s.x + s.w - box_w, row_top + 1.f);
    const ImVec2 box_max(s.x + s.w, row_top + 19.f);
    int value = Config::Instance().GetInt(key, 0);
    value = std::clamp(value, 0, count - 1);

    if (RowVisible(s, row_h)) {
        s.dl->AddText(ImVec2(s.x, row_top + 2.5f), ColText, label);
        s.dl->AddRectFilled(box_min, box_max, IM_COL32(32, 32, 32, 255), 2.f);
        s.dl->AddRect(box_min, box_max, IM_COL32(54, 54, 54, 255), 1.f, 2.f);
        s.dl->AddText(ImVec2(box_min.x + 7.f, row_top + 3.5f), ColText, items[value]);
        const ImVec2 arrow_c(box_max.x - 12.f, row_top + 9.5f);
        const ImVec2 pts[] = {{arrow_c.x - 4.f, arrow_c.y - 2.f}, {arrow_c.x + 4.f, arrow_c.y - 2.f}, {arrow_c.x, arrow_c.y + 3.f}};
        s.dl->AddTriangleFilled(pts[0], pts[1], pts[2], ColTextDim);

        ImGui::PushID(key);
        ImGui::SetCursorScreenPos(box_min);
        if (ImGui::InvisibleButton("##combo", ImVec2(box_w, 18.f))) {
            ImGui::OpenPopup("##combo_popup");
        }
        ImGui::PushStyleColor(ImGuiCol_PopupBg, IM_COL32(24, 24, 24, 255));
        ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(54, 54, 54, 255));
        ImGui::PushStyleColor(ImGuiCol_Header, IM_COL32(52, 52, 52, 255));
        ImGui::PushStyleColor(ImGuiCol_HeaderHovered, IM_COL32(64, 64, 64, 255));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(4, 4));
        if (ImGui::BeginPopup("##combo_popup")) {
            for (int i = 0; i < count; ++i) {
                const bool selected = (i == value);
                if (ImGui::Selectable(items[i], selected, 0, ImVec2(box_w, 0))) {
                    Config::Instance().SetInt(key, i);
                }
                if (selected) ImGui::SetItemDefaultFocus();
            }
            ImGui::EndPopup();
        }
        ImGui::PopStyleVar();
        ImGui::PopStyleColor(4);
        ImGui::PopID();
    }
    s.y += row_h;
}

bool TextInputRow(RowState& s, const char* id, char* buf, std::size_t buf_size) {
    bool changed = false;
    if (RowVisible(s, 24.f)) {
        ImGui::PushID(id);
        ImGui::SetCursorScreenPos(ImVec2(s.x, s.y + 2.f));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32(28, 28, 28, 255));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32(34, 34, 34, 255));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32(34, 34, 34, 255));
        ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(50, 50, 50, 255));
        ImGui::PushStyleColor(ImGuiCol_Text, ColText);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 2.f);
        ImGui::SetNextItemWidth(s.w);
        changed = ImGui::InputText("##text", buf, buf_size);
        ImGui::PopStyleVar(2);
        ImGui::PopStyleColor(5);
        ImGui::PopID();
    }
    s.y += 24.f;
    return changed;
}

bool ButtonRow(RowState& s, const char* label, float height = 24.f) {
    const float row_top = s.y;
    bool clicked = false;
    if (RowVisible(s, height)) {
        const ImVec2 mn(s.x, row_top + 1.f);
        const ImVec2 mx(s.x + s.w, row_top + height - 1.f);
        ImGui::PushID(label);
        ImGui::SetCursorScreenPos(mn);
        clicked = ImGui::InvisibleButton("##btn", ImVec2(s.w, height - 2.f));
        ImGui::PopID();
        const bool hovered = Hovered(mn, mx);
        s.dl->AddRectFilled(mn, mx, hovered ? IM_COL32(48, 48, 48, 255) : IM_COL32(34, 34, 34, 255), 2.f);
        s.dl->AddRect(mn, mx, IM_COL32(58, 58, 58, 255), 1.f, 2.f);
        const ImVec2 ts = ImGui::CalcTextSize(label);
        s.dl->AddText(ImVec2(mn.x + (s.w - ts.x) * 0.5f, mn.y + (height - 2.f - ts.y) * 0.5f), ColText, label);
    }
    s.y += height;
    return clicked;
}

void DrawIconCrosshair(ImDrawList* dl, const ImVec2& c, ImU32 col) {
    dl->AddCircle(c, 7.f, col, 24, 1.4f);
    dl->AddLine(ImVec2(c.x - 11.f, c.y), ImVec2(c.x - 8.f, c.y), col, 1.4f);
    dl->AddLine(ImVec2(c.x + 8.f, c.y), ImVec2(c.x + 11.f, c.y), col, 1.4f);
    dl->AddLine(ImVec2(c.x, c.y - 11.f), ImVec2(c.x, c.y - 8.f), col, 1.4f);
    dl->AddLine(ImVec2(c.x, c.y + 8.f), ImVec2(c.x, c.y + 11.f), col, 1.4f);
    dl->AddCircleFilled(c, 1.6f, col, 12);
}

void DrawIconEye(ImDrawList* dl, const ImVec2& c, ImU32 col, ImU32 pupil_col) {
    ImVec2 pts[28];
    constexpr int kSeg = 28;
    for (int i = 0; i < kSeg; ++i) {
        const float a = static_cast<float>(i) / static_cast<float>(kSeg) * 6.2831853f;
        pts[i] = ImVec2(c.x + std::cos(a) * 11.f, c.y + std::sin(a) * 6.2f);
    }
    dl->AddPolyline(pts, kSeg, col, true, 1.4f);
    dl->AddCircleFilled(c, 3.4f, col, 16);
    dl->AddCircleFilled(c, 1.5f, pupil_col, 12);
}

void DrawIconGear(ImDrawList* dl, const ImVec2& c, ImU32 col, ImU32 hole_col) {
    for (int i = 0; i < 8; ++i) {
        const float a = static_cast<float>(i) / 8.f * 6.2831853f;
        const ImVec2 from(c.x + std::cos(a) * 5.5f, c.y + std::sin(a) * 5.5f);
        const ImVec2 to(c.x + std::cos(a) * 9.5f, c.y + std::sin(a) * 9.5f);
        dl->AddLine(from, to, col, 2.6f);
    }
    dl->AddCircle(c, 6.8f, col, 24, 1.6f);
    dl->AddCircleFilled(c, 2.4f, hole_col, 16);
}

void DrawIconSliders(ImDrawList* dl, const ImVec2& c, ImU32 col, ImU32 knob_bg) {
    const float offs[3] = {-6.f, 0.f, 6.f};
    const float knobs[3] = {-4.f, 4.f, -1.f};
    for (int i = 0; i < 3; ++i) {
        const float y = c.y + offs[i];
        dl->AddLine(ImVec2(c.x - 10.f, y), ImVec2(c.x + 10.f, y), col, 1.4f);
        dl->AddCircleFilled(ImVec2(c.x + knobs[i], y), 3.4f, col, 16);
        dl->AddCircle(ImVec2(c.x + knobs[i], y), 3.4f, knob_bg, 16, 1.2f);
    }
}

void DrawIconStar(ImDrawList* dl, const ImVec2& c, ImU32 col) {
    ImVec2 pts[10];
    for (int i = 0; i < 10; ++i) {
        const float a = -1.5707963f + static_cast<float>(i) / 10.f * 6.2831853f;
        const float r = (i % 2 == 0) ? 10.f : 4.4f;
        pts[i] = ImVec2(c.x + std::cos(a) * r, c.y + std::sin(a) * r);
    }
    dl->AddConvexPolyFilled(pts, 10, col);
}

void DrawIcon(ImDrawList* dl, int tab, const ImVec2& c, ImU32 col, ImU32 bg) {
    switch (tab) {
        case 0: DrawIconCrosshair(dl, c, col); break;
        case 1: DrawIconEye(dl, c, col, bg); break;
        case 2: DrawIconGear(dl, c, col, bg); break;
        case 3: DrawIconSliders(dl, c, col, bg); break;
        default: DrawIconStar(dl, c, col); break;
    }
}

} // namespace

Menu& Menu::Instance() {
    static Menu menu;
    return menu;
}

void Menu::Init() {
    Localization::Instance().Init();
    Themes::Instance().Init();
    InventoryScene::Instance().Init();
    SyncBindsToManager();
    if (!filter_text_init_) {
        const std::string text = Config::Instance().GetString(cfg::keys::kFeaturesFilterChatText, "");
        std::snprintf(filter_text_, sizeof(filter_text_), "%s", text.c_str());
        filter_text_init_ = true;
    }
    Log::Info("menu", "[menu] initialized");
}

void Menu::Shutdown() {}

void Menu::Toggle() {
    visible_ = !visible_;
    if (!visible_) capturing_bind_.clear();
}

void Menu::DrawSidebar() {}

void Menu::DrawSearch() {}

void Menu::DrawTopbar(ImDrawList* draw_list, const ImVec2& win_pos) {
    const ImVec2 win_max(win_pos.x + kWindowW, win_pos.y + kTopbarH);
    draw_list->AddRectFilled(win_pos, win_max, ColTopbar);

    // Rainbow gradient line under the top bar.
    static const ImU32 kLineStops[] = {
        IM_COL32(255, 0, 170, 255), IM_COL32(255, 40, 0, 255), IM_COL32(255, 160, 0, 255),
        IM_COL32(255, 230, 0, 255), IM_COL32(80, 230, 60, 255), IM_COL32(0, 215, 255, 255),
    };
    constexpr int kSegments = 120;
    for (int i = 0; i < kSegments; ++i) {
        const float x0 = win_pos.x + kWindowW * static_cast<float>(i) / static_cast<float>(kSegments);
        const float x1 = win_pos.x + kWindowW * static_cast<float>(i + 1) / static_cast<float>(kSegments);
        draw_list->AddRectFilled(ImVec2(x0, win_pos.y + kTopbarH), ImVec2(x1 + 1.f, win_pos.y + kTopbarH + 2.f),
                                 GradientAt(static_cast<float>(i) / static_cast<float>(kSegments - 1), kLineStops, 6));
    }

    // Five tab icons, centered.
    constexpr float btn_w = 30.f;
    constexpr float btn_h = 26.f;
    constexpr float btn_gap = 6.f;
    constexpr float total_w = 5.f * btn_w + 4.f * btn_gap;
    const float start_x = win_pos.x + (kWindowW - total_w) * 0.5f;
    const float btn_y = win_pos.y + (kTopbarH - btn_h) * 0.5f;
    bool hovering_icon = false;

    for (int i = 0; i < 5; ++i) {
        const ImVec2 mn(start_x + static_cast<float>(i) * (btn_w + btn_gap), btn_y);
        const ImVec2 mx(mn.x + btn_w, mn.y + btn_h);
        const bool hovered = Hovered(mn, mx);
        const bool selected = (tab_ == i);
        hovering_icon = hovering_icon || hovered;

        const ImU32 bg = selected ? IM_COL32(38, 38, 38, 255) : (hovered ? ColIconBgHover : ColIconBg);
        const ImU32 border = selected ? ColIconSelected : (hovered ? IM_COL32(84, 84, 84, 255) : ColIconBorder);
        draw_list->AddRectFilled(mn, mx, bg, 4.f);
        draw_list->AddRect(mn, mx, border, selected ? 1.5f : 1.2f, 4.f);

        const ImVec2 center(mn.x + btn_w * 0.5f, mn.y + btn_h * 0.5f);
        const ImU32 icon_col = selected ? IM_COL32(255, 255, 255, 255) : IM_COL32(205, 205, 205, 255);
        DrawIcon(draw_list, i, center, icon_col, bg);

        if (hovered && ImGui::IsMouseClicked(0)) {
            tab_ = i;
        }
    }

    // "anomea.vip" wordmark, top right, rainbow gradient per letter.
    static const char* kBrand = "anomea.vip";
    static const ImU32 kBrandStops[] = {
        IM_COL32(255, 64, 40, 255), IM_COL32(255, 150, 0, 255), IM_COL32(255, 222, 0, 255),
        IM_COL32(70, 224, 80, 255), IM_COL32(40, 205, 225, 255),
    };
    const float brand_w = ImGui::CalcTextSize(kBrand).x;
    const float brand_h = ImGui::GetFontSize();
    float cx = win_pos.x + kWindowW - 14.f - brand_w;
    const float cy = win_pos.y + (kTopbarH - brand_h) * 0.5f;
    const int len = static_cast<int>(std::strlen(kBrand));
    for (int i = 0; i < len; ++i) {
        char ch[2] = {kBrand[i], '\0'};
        const float t = len > 1 ? static_cast<float>(i) / static_cast<float>(len - 1) : 0.f;
        draw_list->AddText(ImVec2(cx, cy), GradientAt(t, kBrandStops, 5), ch);
        cx += ImGui::CalcTextSize(ch).x;
    }

    // Drag the window by the empty parts of the top bar.
    const ImVec2 mouse = ImGui::GetIO().MousePos;
    const bool on_topbar = mouse.x >= win_pos.x && mouse.x <= win_max.x && mouse.y >= win_pos.y && mouse.y <= win_max.y;
    if (ImGui::IsMouseClicked(0) && on_topbar && !hovering_icon) {
        dragging_ = true;
        drag_dx_ = mouse.x - win_pos.x;
        drag_dy_ = mouse.y - win_pos.y;
    }
    if (dragging_) {
        if (ImGui::IsMouseDown(0)) {
            pos_x_ = mouse.x - drag_dx_;
            pos_y_ = mouse.y - drag_dy_;
            ImGui::SetWindowPos("##anomea_menu", ImVec2(pos_x_, pos_y_));
        } else {
            dragging_ = false;
        }
    }
}

void Menu::DrawContent(ImDrawList* draw_list, const ImVec2& win_pos) {
    const ImVec2 body_min(win_pos.x, win_pos.y + kTopbarH + 2.f);
    const ImVec2 body_max(win_pos.x + kWindowW, win_pos.y + kWindowH);
    if (Hovered(body_min, body_max)) {
        const float wheel = ImGui::GetIO().MouseWheel;
        if (wheel != 0.f) {
            scroll_[tab_] = std::clamp(scroll_[tab_] - wheel * 42.f, 0.f, 700.f);
        }
    }

    draw_list->PushClipRect(body_min, body_max, true);
    switch (tab_) {
        case 0: DrawAimTab(draw_list, win_pos); break;
        case 1: DrawVisualsTab(draw_list, win_pos); break;
        case 3: DrawAntiAimTab(draw_list, win_pos); break;
        case 4: DrawConfigTab(draw_list, win_pos); break;
        case 2:
        default: DrawMiscTab(draw_list, win_pos); break;
    }
    draw_list->PopClipRect();
}

namespace {

RowState MakeColumn(ImDrawList* dl, const ImVec2& win, int tab, float scroll, float col_x, float start_offset) {
    RowState s;
    s.dl = dl;
    s.win = win;
    s.x = win.x + col_x;
    s.w = kColW;
    s.y = win.y + kTopbarH + 2.f + start_offset - scroll;
    s.body_top = win.y + kTopbarH + 2.f;
    s.body_bottom = win.y + kWindowH - 6.f;
    (void)tab;
    return s;
}

} // namespace

void Menu::DrawMiscTab(ImDrawList* draw_list, const ImVec2& win_pos) {
    RowState left = MakeColumn(draw_list, win_pos, tab_, scroll_[tab_], kPadX, 14.f);
    SectionHeader(left, "Miscellaneous");
    CheckRow(this, left, "Prevent AFK kick", cfg::keys::kMiscAntiAfk);
    CheckRow(this, left, "Unlock loadout", cfg::keys::kMiscUnlockLoadout);
    CheckRow(this, left, "Disable panorama UI extensions", cfg::keys::kMiscDisablePanoramaExtensions);
    CheckRow(this, left, "Panorama UI extensions", cfg::keys::kMiscPanoramaExtensions, true);
    CheckRow(this, left, "Knifebot", cfg::keys::kFeaturesKnifeBot, true);
    CheckRow(this, left, "Zeusbot", cfg::keys::kFeaturesZeusBot, true);
    CheckRow(this, left, "Blockbot", nullptr, false, nullptr, false);
    CheckRow(this, left, "Automatic weapons", cfg::keys::kMiscAutoPistol);
    CheckRow(this, left, "Quick switch", cfg::keys::kFeaturesQuickSwitch);
    CheckRow(this, left, "Quick plant", cfg::keys::kFeaturesQuickPlant);
    CheckRow(this, left, "Last second objective", cfg::keys::kFeaturesLastSecondObjective, true);
    CheckRow(this, left, "Super toss", cfg::keys::kGrenadePredictionSuperToss);
    CheckRow(this, left, "Automatic grenade release", cfg::keys::kGrenadeReleaseEnabled, true);
    CheckRow(this, left, "Switch knife viewmodel side", cfg::keys::kFeaturesSwitchKnifeSide);
    CheckRow(this, left, "Hit sound", cfg::keys::kFeaturesHitSound);
    CheckRow(this, left, "Headshot sound", cfg::keys::kHitsoundsHeadshotEnabled);
    CheckRow(this, left, "Kill sound", cfg::keys::kHitsoundsKillEnabled);
    CheckRow(this, left, "Auto buy", cfg::keys::kAutoBuyEnabled);
    CheckRow(this, left, "Clan tag spammer", nullptr, false, nullptr, false);
    CheckRow(this, left, "Filter console output", cfg::keys::kFeaturesFilterConsoleOutput);
    CheckRow(this, left, "Filter chat messages", cfg::keys::kFeaturesFilterChat);
    if (TextInputRow(left, "filter_chat_text", filter_text_, sizeof(filter_text_))) {
        Config::Instance().SetString(cfg::keys::kFeaturesFilterChatText, filter_text_);
    }
    CheckRow(this, left, "Reveal enemy team chat", cfg::keys::kFeaturesRevealEnemyChat);
    CheckRow(this, left, "Log damage dealt", cfg::keys::kMiscHitLog, false, cfg::keys::kMiscHitLogColor);
    CheckRow(this, left, "Log damage taken", cfg::keys::kMiscHurtLog, false, cfg::keys::kMiscHurtLogColor);
    CheckRow(this, left, "Log weapon purchases", nullptr, false, nullptr, false);

    RowState right = MakeColumn(draw_list, win_pos, tab_, scroll_[tab_], kPadX + kColW + kColGap, 14.f);
    SectionHeader(right, "Movement");
    CheckRow(this, right, "Bunny hop", cfg::keys::kMovementBunnyhop);
    CheckRow(this, right, "Air strafe", cfg::keys::kMovementAirstrafe, true);
    CheckRow(this, right, "Avoid collisions", cfg::keys::kNlMovementAvoidCollisions);
    CheckRow(this, right, "Jump bug", cfg::keys::kMovementJumpbug, true);
    CheckRow(this, right, "No fall damage", cfg::keys::kNlMovementNoFallDamage);
    CheckRow(this, right, "No land inaccuracy", cfg::keys::kNlMovementNoLandPenalty, true);
    CheckRow(this, right, "Crouch in air", cfg::keys::kNlMovementCrouchInAir);
    CheckRow(this, right, "Ramp boost", cfg::keys::kNlMovementRampBoost, true);
    CheckRow(this, right, "Jump at edge", cfg::keys::kMovementEdgeJump, true);
    CheckRow(this, right, "Stop at edge", cfg::keys::kNlMovementEdgeQuickStop);
    CheckRow(this, right, "Easy strafe", cfg::keys::kMovementStrafeAssist);
    CheckRow(this, right, "Fast walk", cfg::keys::kNlMovementFastWalk);
    CheckRow(this, right, "Fast ladder", cfg::keys::kMovementFastLadder);
    CheckRow(this, right, "Standalone quick stop", cfg::keys::kMovementQuickStop);
    CheckRow(this, right, "Slow motion", cfg::keys::kNlMovementSlowWalk, true);

    right.y += 12.f;
    SectionHeader(right, "Matchmaking");
    CheckRow(this, right, "Auto-accept matchmaking", cfg::keys::kMiscAutoAccept);
    CheckRow(this, right, "Override matchmaking region", cfg::keys::kMiscOverrideMatchmakingRegion);
    CheckRow(this, right, "Reveal matchmaking ranks", cfg::keys::kMiscRevealRank);
}

void Menu::DrawAimTab(ImDrawList* draw_list, const ImVec2& win_pos) {
    RowState left = MakeColumn(draw_list, win_pos, tab_, scroll_[tab_], kPadX, 14.f);
    SectionHeader(left, "Ragebot");
    CheckRow(this, left, "Enabled", cfg::keys::kRagebotEnabled);
    CheckRow(this, left, "Automatic fire", cfg::keys::kRagebotAutomaticFire);
    CheckRow(this, left, "Auto scope", cfg::keys::kRagebotAutoScope);
    CheckRow(this, left, "Auto stop", cfg::keys::kRagebotAutoStop);
    CheckRow(this, left, "Double tap", cfg::keys::kRagebotDoubleTap, true);
    CheckRow(this, left, "Duck peek assist", cfg::keys::kRagebotDuckPeekAssist);
    CheckRow(this, left, "Force shot", cfg::keys::kRagebotForceShot);
    CheckRow(this, left, "Refine shot", cfg::keys::kRagebotRefineShot);
    CheckRow(this, left, "Backtrack (history)", cfg::keys::kRagebotHistory);
    CheckRow(this, left, "Lethal", cfg::keys::kRagebotLethal);
    CheckRow(this, left, "Prepare revolver", cfg::keys::kRagebotPrepareRevolver);
    CheckRow(this, left, "Remove spread", cfg::keys::kRagebotRemoveSpread);
    SliderRowF(left, "Min damage", cfg::keys::kRagebotMinDamage, 0.f, 100.f, "%.0f");
    SliderRowF(left, "Hitchance", cfg::keys::kRagebotHitchance, 0.f, 100.f, "%.0f");
    SliderRowF(left, "Max FOV", cfg::keys::kRagebotMaxFov, 0.f, 180.f, "%.0f");
    CheckRow(this, left, "Min damage override", cfg::keys::kRagebotMinDamageOverride);
    SliderRowF(left, "Override damage", cfg::keys::kRagebotMinDamageOverrideValue, 0.f, 100.f, "%.0f");
    CheckRow(this, left, "Hitchance override", cfg::keys::kRagebotHitchanceOverride);
    SliderRowF(left, "Override hitchance", cfg::keys::kRagebotHitchanceOverrideValue, 0.f, 100.f, "%.0f");
    SliderRowI(left, "Max walls", cfg::keys::kRagebotLimitersMaxWalls, 0, 8);
    SliderRowI(left, "Kill delay", cfg::keys::kRagebotLimitersKillDelay, 0, 500);

    RowState right = MakeColumn(draw_list, win_pos, tab_, scroll_[tab_], kPadX + kColW + kColGap, 14.f);
    SectionHeader(right, "Legitbot");
    CheckRow(this, right, "Enabled", cfg::keys::kLegitbotEnabled);
    SliderRowF(right, "Smooth", cfg::keys::kLegitbotG, 0.f, 30.f, "%.1f");
    CheckRow(this, right, "RCS", cfg::keys::kLegitbotRcs);
    SliderRowF(right, "RCS pitch", cfg::keys::kLegitbotRcsPitch, 0.f, 100.f, "%.0f");
    SliderRowF(right, "RCS yaw", cfg::keys::kLegitbotRcsYaw, 0.f, 100.f, "%.0f");
    CheckRow(this, right, "Triggerbot", cfg::keys::kLegitbotTriggerEnabled);
    SliderRowI(right, "Trigger delay", cfg::keys::kLegitbotTriggerDelay, 0, 250);
    CheckRow(this, right, "Standalone triggerbot", cfg::keys::kTriggerbotEnabled);
}

void Menu::DrawVisualsTab(ImDrawList* draw_list, const ImVec2& win_pos) {
    RowState left = MakeColumn(draw_list, win_pos, tab_, scroll_[tab_], kPadX, 14.f);
    SectionHeader(left, "Player ESP & Chams");
    CheckRow(this, left, "Box ESP", cfg::keys::kBoxEnabled);
    ColorRow(left, "Enemy chams color", cfg::keys::kModelEnemyPlayer);
    CheckRow(this, left, "Enemy chams through walls", cfg::keys::kModelEnemyBehindWalls);
    CheckRow(this, left, "Enemy on-shot chams", cfg::keys::kModelEnemyOnShot);
    CheckRow(this, left, "Enemy history chams", cfg::keys::kModelEnemyHistory);
    CheckRow(this, left, "Ragdoll chams", cfg::keys::kModelEnemyRagdolls);
    CheckRow(this, left, "Team chams", cfg::keys::kModelTeamPlayer);
    CheckRow(this, left, "Team chams through walls", cfg::keys::kModelTeamBehindWalls);
    CheckRow(this, left, "Local chams", cfg::keys::kModelLocalPlayer);
    CheckRow(this, left, "Local weapon chams", cfg::keys::kModelLocalWeapon);
    CheckRow(this, left, "Local arms chams", cfg::keys::kModelLocalArms);
    CheckRow(this, left, "Local skeleton", cfg::keys::kModelLocalSkeleton);
    SectionHeader(left, "Hitmarker & Tracers");
    CheckRow(this, left, "Hitmarker", cfg::keys::kHitmarkerEnabled);
    ColorRow(left, "Hitmarker color", cfg::keys::kHitmarkerColor);
    ColorRow(left, "Kill hitmarker color", cfg::keys::kHitmarkerKillColor);
    SliderRowF(left, "Hitmarker size", cfg::keys::kHitmarkerSize, 2.f, 30.f, "%.0f");
    SliderRowF(left, "Hitmarker thickness", cfg::keys::kHitmarkerThickness, 1.f, 6.f, "%.1f");
    SliderRowF(left, "Hitmarker duration", cfg::keys::kHitmarkerDuration, 0.f, 2.f, "%.2f");
    CheckRow(this, left, "Bullet tracers", cfg::keys::kTracersEnabled);
    ColorRow(left, "Tracers color", cfg::keys::kTracersColor);
    SliderRowF(left, "Tracers thickness", cfg::keys::kTracersThickness, 0.5f, 5.f, "%.1f");
    CheckRow(this, left, "Trail", cfg::keys::kTrailEnabled);
    ColorRow(left, "Trail color", cfg::keys::kTrailColor);
    SectionHeader(left, "Skins & Pets");
    CheckRow(this, left, "Skin changer", cfg::keys::kSkinsEnabled);
    CheckRow(this, left, "Inventory", cfg::keys::kSkinsInventory);
    CheckRow(this, left, "Pets", cfg::keys::kPetsEnabled);

    RowState right = MakeColumn(draw_list, win_pos, tab_, scroll_[tab_], kPadX + kColW + kColGap, 14.f);
    SectionHeader(right, "World & HUD");
    CheckRow(this, right, "Override FOV", cfg::keys::kFovEnabled);
    SliderRowF(right, "FOV value", cfg::keys::kFovValue, 60.f, 140.f, "%.0f");
    CheckRow(this, right, "Third person", cfg::keys::kThirdPersonEnabled);
    SliderRowF(right, "Third person distance", cfg::keys::kThirdPersonDistance, 50.f, 300.f, "%.0f");
    CheckRow(this, right, "Viewmodel", cfg::keys::kViewmodelEnabled);
    SliderRowF(right, "Viewmodel FOV", cfg::keys::kViewmodelFov, 40.f, 120.f, "%.0f");
    CheckRow(this, right, "Watermark", cfg::keys::kWatermarkEnabled);
    CheckRow(this, right, "Spectators list", cfg::keys::kSpectatorsEnabled);
    CheckRow(this, right, "Bomb text", cfg::keys::kBombTextEnabled);
    CheckRow(this, right, "Indicators", cfg::keys::kIndicatorsEnabled);
    CheckRow(this, right, "Hotkey list", cfg::keys::kHotkeyListEnabled);
    CheckRow(this, right, "Autopeek", cfg::keys::kAutopeekEnabled);
    ColorRow(right, "Autopeek color", cfg::keys::kAutopeekColor);
    SectionHeader(right, "Removals");
    CheckRow(this, right, "Remove flash", cfg::keys::kRemovalsFlash);
    CheckRow(this, right, "Remove smoke", cfg::keys::kRemovalsSmoke);
    CheckRow(this, right, "Remove scope overlay", cfg::keys::kRemovalsScope);
    CheckRow(this, right, "Remove recoil", cfg::keys::kRemovalsRecoil);
    CheckRow(this, right, "Remove fog", cfg::keys::kRemovalsFog);
    CheckRow(this, right, "Remove decals", cfg::keys::kRemovalsDecals);
    CheckRow(this, right, "Remove shadows", cfg::keys::kRemovalsShadows);
    CheckRow(this, right, "Remove legs", cfg::keys::kRemovalsLegs);
    CheckRow(this, right, "Remove damage indicator", cfg::keys::kRemovalsDamageIndicator);
    SectionHeader(right, "World FX");
    CheckRow(this, right, "World fog", cfg::keys::kWorldFog);
    ColorRow(right, "Fog color", cfg::keys::kWorldFogColor);
    SliderRowF(right, "Fog density", cfg::keys::kWorldFogDensity, 0.f, 2.f, "%.2f");
    CheckRow(this, right, "Bloom", cfg::keys::kWorldBloom);
    SliderRowF(right, "Bloom amount", cfg::keys::kWorldBloomAmount, 0.f, 3.f, "%.2f");
    CheckRow(this, right, "Gamma", cfg::keys::kWorldGamma);
    SliderRowF(right, "Gamma value", cfg::keys::kWorldGammaValue, 0.2f, 3.f, "%.2f");
    CheckRow(this, right, "Weather", cfg::keys::kWeatherEnabled);
    SliderRowF(right, "Weather density", cfg::keys::kWeatherDensity, 0.f, 3.f, "%.2f");
    SectionHeader(right, "Overlays");
    CheckRow(this, right, "Scope overlay", cfg::keys::kScopeEnabled);
    CheckRow(this, right, "Spread circle", cfg::keys::kSpreadCircleEnabled);
    ColorRow(right, "Spread circle color", cfg::keys::kSpreadCircleColor);
    CheckRow(this, right, "Penetration crosshair", cfg::keys::kPenCrosshairEnabled);
    CheckRow(this, right, "Inferno radius", cfg::keys::kInfernoRadiusEnabled);
    CheckRow(this, right, "Smoke radius", cfg::keys::kSmokeRadiusEnabled);
    CheckRow(this, right, "Vignette", cfg::keys::kScreenVignette);
    CheckRow(this, right, "Chromatic aberration", cfg::keys::kScreenChromatic);
    CheckRow(this, right, "Rain overlay", cfg::keys::kScreenRain);
}

void Menu::DrawAntiAimTab(ImDrawList* draw_list, const ImVec2& win_pos) {
    static const char* const kPitchItems[] = {"Off", "Down", "Up", "Min", "Max", "Custom"};
    static const char* const kYawItems[] = {"Off", "Backward", "Spin", "Random", "Custom"};
    static const char* const kJitterItems[] = {"None", "Center", "Offset", "Random"};

    RowState left = MakeColumn(draw_list, win_pos, tab_, scroll_[tab_], kPadX, 14.f);
    SectionHeader(left, "Anti-aim");
    CheckRow(this, left, "Enabled", cfg::keys::kAntiaimEnabled);
    CheckRow(this, left, "Disable on use", cfg::keys::kAntiaimDisableOnUse);
    CheckRow(this, left, "Fast weapon switch", cfg::keys::kAntiaimFastWeaponSwitch);
    CheckRow(this, left, "Hide shots", cfg::keys::kAntiaimHideShots);
    CheckRow(this, left, "Leg movement", cfg::keys::kAntiaimLegMovement);
    ComboRow(left, "Pitch", cfg::keys::kAntiaimPitch, kPitchItems, 6);
    SliderRowF(left, "Pitch custom", cfg::keys::kAntiaimPitchCustom, -89.f, 89.f, "%.0f");
    ComboRow(left, "Yaw", cfg::keys::kAntiaimYaw, kYawItems, 5);
    SliderRowF(left, "Yaw custom", cfg::keys::kAntiaimYawCustom, -180.f, 180.f, "%.0f");
    SliderRowF(left, "Yaw offset", cfg::keys::kAntiaimYawOffset, -180.f, 180.f, "%.0f");
    SliderRowF(left, "Spin speed", cfg::keys::kAntiaimSpinSpeed, 0.f, 60.f, "%.0f");
    SliderRowF(left, "Spin range", cfg::keys::kAntiaimSpinRange, 0.f, 180.f, "%.0f");
    CheckRow(this, left, "Jitter", cfg::keys::kAntiaimJitter);
    ComboRow(left, "Jitter type", cfg::keys::kAntiaimJitterType, kJitterItems, 4);
    SliderRowF(left, "Jitter range", cfg::keys::kAntiaimJitterRange, 0.f, 180.f, "%.0f");
    CheckRow(this, left, "Disable jitter in air", cfg::keys::kAntiaimJitterDisableAir);
    CheckRow(this, left, "Mouse override", cfg::keys::kAntiaimMouseOverride);
    SliderRowF(left, "Mouse sensitivity", cfg::keys::kAntiaimMouseOverrideSensitivity, 0.1f, 3.f, "%.2f");
    SliderRowF(left, "Mouse deadzone", cfg::keys::kAntiaimMouseOverrideDeadzone, 0.f, 1.f, "%.2f");

    RowState right = MakeColumn(draw_list, win_pos, tab_, scroll_[tab_], kPadX + kColW + kColGap, 14.f);
    SectionHeader(right, "Grenade");
    CheckRow(this, right, "Prediction", cfg::keys::kGrenadePredictionEnabled);
    ColorRow(right, "Prediction color", cfg::keys::kGrenadePredictionColor);
    CheckRow(this, right, "Warning", cfg::keys::kGrenadeWarningEnabled);
    CheckRow(this, right, "Automatic release", cfg::keys::kGrenadeReleaseEnabled, true);
    SliderRowF(right, "Release min damage", cfg::keys::kGrenadeReleaseMinDamage, 0.f, 100.f, "%.0f");
    right.y += 10.f;
    SectionHeader(right, "Movement extras");
    CheckRow(this, right, "Long jump", cfg::keys::kMovementLongJump);
    CheckRow(this, right, "Mini jump", cfg::keys::kMovementMiniJump);
    CheckRow(this, right, "Null strafe", cfg::keys::kMovementNullStrafe);
    CheckRow(this, right, "Pixel surf", cfg::keys::kMovementPixelSurf);
    CheckRow(this, right, "Fireman", cfg::keys::kMovementFireman);
    CheckRow(this, right, "Ladder jump", cfg::keys::kMovementLadderJump);
    CheckRow(this, right, "Mouse limiter", cfg::keys::kMovementMouseLimiter);
    SliderRowF(right, "Mouse limiter divisor", cfg::keys::kMovementMouseLimiterDivisor, 1.f, 8.f, "%.1f");
    CheckRow(this, right, "Slide walk", cfg::keys::kMovementSlideWalk);
    CheckRow(this, right, "Texture bug", cfg::keys::kMovementTextureBug);
}

void Menu::DrawConfigTab(ImDrawList* draw_list, const ImVec2& win_pos) {
    RowState left = MakeColumn(draw_list, win_pos, tab_, 0.f, kPadX, 14.f);
    SectionHeader(left, "Profiles");
    if (RowVisible(left, 24.f)) {
        draw_list->AddText(ImVec2(left.x, left.y + 3.f), ColTextDim, "Profile name");
    }
    left.y += 18.f;
    TextInputRow(left, "profile_name", profile_name_, sizeof(profile_name_));
    left.y += 8.f;
    if (ButtonRow(left, "Save profile")) {
        Config::Instance().SaveProfile(profile_name_);
    }
    left.y += 6.f;
    if (ButtonRow(left, "Load profile")) {
        if (Config::Instance().LoadProfile(profile_name_)) {
            SyncBindsToManager();
        }
    }
    left.y += 6.f;
    if (ButtonRow(left, "Reset to defaults")) {
        Config::Instance().ResetDefaults();
        SyncBindsToManager();
        const std::string text = Config::Instance().GetString(cfg::keys::kFeaturesFilterChatText, "");
        std::snprintf(filter_text_, sizeof(filter_text_), "%s", text.c_str());
    }

    RowState right = MakeColumn(draw_list, win_pos, tab_, 0.f, kPadX + kColW + kColGap, 14.f);
    SectionHeader(right, "Menu");
    const char* const lines[] = {
        "INSERT - show / hide menu",
        "",
        "Click a [ ] slot, then press a key",
        "to bind it. ESC cancels, DEL clears.",
        "",
        "Local build - for offline / local",
        "games and video recording only.",
        "",
        "anomea.vip",
    };
    for (const char* line : lines) {
        if (RowVisible(right, kRowH)) {
            draw_list->AddText(ImVec2(right.x, right.y + 2.5f), ColTextDim, line);
        }
        right.y += kRowH;
    }
}

void Menu::Render() {
    if (!visible_) return;

    // Bind capture: assign the next pressed key (ESC cancels, DEL clears).
    if (!capturing_bind_.empty()) {
        const std::string feature_key = capturing_bind_;
        const unsigned long now = static_cast<unsigned long>(GetTickCount());
        if ((GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0) {
            capturing_bind_.clear();
        } else if ((GetAsyncKeyState(VK_DELETE) & 0x8000) != 0) {
            Config::Instance().SetKeybind(BindConfigKey(feature_key.c_str()), Keybind{});
            Binds::Instance().Remove(feature_key);
            capturing_bind_.clear();
        } else {
            for (int vk = 1; vk <= 255; ++vk) {
                if (vk == VK_ESCAPE || vk == VK_DELETE) continue;
                if (vk == VK_LBUTTON && now - capture_started_ms_ < 250) continue;
                if ((GetAsyncKeyState(vk) & 0x8000) != 0) {
                    Keybind bind = Config::Instance().GetKeybind(BindConfigKey(feature_key.c_str()));
                    bind.key = vk;
                    Config::Instance().SetKeybind(BindConfigKey(feature_key.c_str()), bind);
                    Binds::Instance().Set(feature_key, vk, bind.mode);
                    capturing_bind_.clear();
                    break;
                }
            }
        }
    }

    ImGui::SetNextWindowSize(ImVec2(kWindowW, kWindowH), ImGuiCond_Always);
    ImGui::SetNextWindowPos(ImVec2(pos_x_, pos_y_), placed_ ? ImGuiCond_Always : ImGuiCond_FirstUseEver);
    placed_ = true;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.f);
    ImGui::PushStyleColor(ImGuiCol_Border, IM_COL32(42, 42, 42, 255));
    const int flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar |
                      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##anomea_menu", nullptr, flags)) {
        const ImVec2 win_pos = ImGui::GetWindowPos();
        ImDrawList* dl = ImGui::GetWindowDrawList();
        const ImVec2 win_max(win_pos.x + kWindowW, win_pos.y + kWindowH);
        dl->AddRectFilled(win_pos, win_max, ColWindowBg);

        DrawTopbar(dl, win_pos);
        DrawContent(dl, win_pos);
    }
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(2);
}

} // namespace nl::menu
