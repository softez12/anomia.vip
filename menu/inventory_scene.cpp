#include "menu/inventory_scene.hpp"
#include "core/log.hpp"

namespace nl::menu {

InventoryScene& InventoryScene::Instance() {
    static InventoryScene scene;
    return scene;
}

void InventoryScene::Init() {
    Log::Info("menu", "[menu] inventory scene ready");
}

void InventoryScene::ShowAgentScene(int team, int agent, bool preview, int seed) {
    (void)team; (void)agent; (void)preview; (void)seed;
    open_ = true;
    kind_ = InvSceneKind::Agent;
}

void InventoryScene::ShowAgentViewScene(int team, int agent, bool preview, const InvSceneSize& size) {
    (void)team; (void)agent; (void)preview; (void)size;
    open_ = true;
    kind_ = InvSceneKind::Agent;
}

void InventoryScene::ShowWeaponScene(const SceneItem& item, bool preview, const InvSceneSize& size) {
    (void)item; (void)preview; (void)size;
    open_ = true;
    kind_ = InvSceneKind::Weapon;
}

void InventoryScene::ShowFlatScene(InvSceneKind kind, int index, const std::string& name, bool preview, const InvSceneSize& size) {
    (void)index; (void)name; (void)preview; (void)size;
    open_ = true;
    kind_ = kind;
}

void InventoryScene::SyncItem(SceneItem& item, const std::string& name, bool equipped) {
    item.name = name;
    item.equipped = equipped;
}

void InventoryScene::Close() {
    open_ = false;
}

void InventoryScene::Render() {
    if (!open_) return;
}

} // namespace nl::menu
