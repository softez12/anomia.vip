#pragma once
#include <string>

struct ImVec2;
struct ImDrawList;

namespace nl::menu {

class Menu {
public:
    static Menu& Instance();
    void Init();
    void Render();
    void Shutdown();
    bool visible() const { return visible_; }
    void Toggle();
    void SetTab(int tab) { tab_ = tab; }
    int tab() const { return tab_; }
    void SetLanguage(const std::string& language) { language_ = language; }
    const std::string& language() const { return language_; }
    void StartBindCapture(const char* feature_key, unsigned long now_ms) {
        capturing_bind_ = feature_key ? feature_key : "";
        capture_started_ms_ = now_ms;
    }
    bool IsCapturingBind(const char* feature_key) const {
        return feature_key && capturing_bind_ == feature_key;
    }

private:
    void DrawSidebar();
    void DrawTopbar(ImDrawList* draw_list, const ImVec2& win_pos);
    void DrawContent(ImDrawList* draw_list, const ImVec2& win_pos);
    void DrawSearch();
    void DrawAimTab(ImDrawList* draw_list, const ImVec2& win_pos);
    void DrawVisualsTab(ImDrawList* draw_list, const ImVec2& win_pos);
    void DrawMiscTab(ImDrawList* draw_list, const ImVec2& win_pos);
    void DrawAntiAimTab(ImDrawList* draw_list, const ImVec2& win_pos);
    void DrawConfigTab(ImDrawList* draw_list, const ImVec2& win_pos);

    bool visible_ = true;
    int tab_ = 2; // gear / Miscellaneous page is open by default (see screenshot)
    std::string language_ = "en";
    std::string search_;

    // Window placement (custom dragging by the top bar).
    float pos_x_ = 140.f;
    float pos_y_ = 90.f;
    bool placed_ = false;
    bool dragging_ = false;
    float drag_dx_ = 0.f;
    float drag_dy_ = 0.f;

    float scroll_[5] = {};
    char filter_text_[256] = {};
    bool filter_text_init_ = false;
    char profile_name_[64] = "default";
    std::string capturing_bind_; // config key whose bind is being captured
    unsigned long capture_started_ms_ = 0;
};

} // namespace nl::menu
