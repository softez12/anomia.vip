#pragma once
#include <string>

namespace nl::menu {

enum class InvSceneKind { Agent, Weapon, Glove, Knife, MusicKit, Medal, Patch, Charm, Pet };

struct InvSceneSize {
    int width = 0;
    int height = 0;
};

struct SceneItem {
    std::string name;
    int def_index = 0;
    int paint_kit = 0;
    bool equipped = false;
};

class InventoryScene {
public:
    static InventoryScene& Instance();
    void Init();
    void Render();
    void ShowAgentScene(int team, int agent, bool preview, int seed);
    void ShowAgentViewScene(int team, int agent, bool preview, const InvSceneSize& size);
    void ShowWeaponScene(const SceneItem& item, bool preview, const InvSceneSize& size);
    void ShowFlatScene(InvSceneKind kind, int index, const std::string& name, bool preview, const InvSceneSize& size);
    void SyncItem(SceneItem& item, const std::string& name, bool equipped);
    void Close();

private:
    bool open_ = false;
    InvSceneKind kind_ = InvSceneKind::Agent;
};

} // namespace nl::menu
