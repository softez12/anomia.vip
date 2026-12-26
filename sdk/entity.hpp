#pragma once
#include "core/types.hpp"
#include <cstdint>
#include <string>

namespace sdk {

class Entity {
public:
    Entity() = default;
    explicit Entity(void* ptr) : ptr_(ptr) {}

    bool valid() const { return ptr_ != nullptr; }
    void* raw() const { return ptr_; }
    explicit operator bool() const { return valid(); }

    int index() const;
    int health() const;
    int team() const;
    int life_state() const;
    bool alive() const;
    bool dormant() const;
    bool is_player() const;
    bool is_enemy() const;
    bool is_visible() const;
    bool is_scoped() const;
    bool has_helmet() const;
    bool has_defuser() const;
    Vec3 origin() const;
    Vec3 eye_position() const;
    Vec3 velocity() const;
    QAngle eye_angles() const;
    float duck_amount() const;
    int flags() const;
    bool on_ground() const;
    float flash_time() const;
    float armor() const;
    int money() const;
    std::string name() const;
    std::string class_name() const;
    std::string weapon_name() const;
    int weapon_def_index() const;
    int item_def_index() const;
    uint64_t steam_id() const;
    void* weapon_services() const;
    void* movement_services() const;
    void* camera_services() const;
    void* observer_services() const;
    void* item_services() const;
    void* aim_punch_services() const;
    void* game_scene_node() const;
    void* collision() const;
    void* render_component() const;
    void* light_component() const;
    void* entity_identity() const;
    void* owner() const;
    void* active_weapon() const;
    void* world_to_screen(const Vec3& world, Vec2& screen) const;

private:
    void* ptr_ = nullptr;
};

class EntityList {
public:
    static EntityList& Instance();
    bool Resolve();
    Entity Get(int index) const;
    Entity LocalPlayer() const;
    Entity LocalController() const;
    int HighestIndex() const;
    int MaxClients() const;
    int Count() const;

private:
    void* list_ = nullptr;
    void* game_entity_system_ = nullptr;
};

} // namespace sdk
