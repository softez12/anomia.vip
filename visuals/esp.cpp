#include "visuals/esp.hpp"
#include "config/config.hpp"
#include "config/config_keys.hpp"
#include "core/globals.hpp"
#include "sdk/entity.hpp"
#include "sdk/trace.hpp"
#include "sdk/view.hpp"

namespace nl::features {

Esp& Esp::Instance() {
    static Esp esp;
    return esp;
}

void Esp::BuildBox(const sdk::Entity& entity, int index) {
    const Vec3 origin = entity.origin();
    const Vec3 head = origin + Vec3{0.f, 0.f, 72.f};
    const Vec3 feet = origin;
    bool on_screen = false;
    const Vec2 top = sdk::View::Instance().WorldToScreen(head, &on_screen);
    if (!on_screen) return;
    const Vec2 bottom = sdk::View::Instance().WorldToScreen(feet, &on_screen);
    if (!on_screen) return;

    EspBox box;
    box.top_left = top;
    box.bottom_right = bottom;
    box.index = index;
    box.health = entity.health();
    box.armor = static_cast<int>(entity.armor());
    box.team = entity.team();
    box.distance = (origin - Globals::Frame().local_origin).length();
    box.visible = sdk::Trace::Instance().IsVisible(Globals::Frame().local_eye, head, Globals::Frame().local_index);
    box.enemy = entity.is_enemy();
    box.name = entity.name();
    box.weapon = entity.weapon_name();
    boxes_.push_back(box);
}

void Esp::Run() {
    boxes_.clear();
    if (!Config::Instance().GetBool(cfg::keys::kBoxEnabled, false)) return;
    const sdk::Entity local = sdk::EntityList::Instance().LocalPlayer();
    if (!local.valid()) return;
    for (int i = 1; i <= sdk::EntityList::Instance().MaxClients(); ++i) {
        sdk::Entity entity = sdk::EntityList::Instance().Get(i);
        if (!entity.valid() || entity.dormant() || !entity.alive()) continue;
        if (entity.index() == local.index()) continue;
        BuildBox(entity, i);
    }
}

void Esp::Render() {
    // Drawing is performed by render::Draw; the ESP module only produces boxes.
}

} // namespace nl::features
