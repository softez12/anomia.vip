#pragma once
#include <cstdint>

// Generated from Test 2/analysis/07_sdk/{patterns,hooks,interfaces}.json.
// RVA = VA - 0x180000000 (ImageBase 0x180000000). Every entry is build-specific:
// resolve through PatternScanner at load time and fall back to the RVA only when
// the module identity matches (see sdk/offsets.cpp).

namespace sdk::data {

struct PatternEntry {
    const char* name;
    const char* module;
    const char* pattern;
    uint32_t rip_offset;
    uint32_t global_rva;
    uint32_t call_site;
};

inline constexpr PatternEntry kPatterns[] = {
    {"entity_list", "client.dll", "48 8B 0D ? ? ? ? 8B FB C1 EB 0E", 3u, 0x9619d0u, 0x3cb39cu},
    {"local_player_controller", "client.dll", "48 39 1D ? ? ? ? 75 04 B0 01", 3u, 0x9619d8u, 0x3cb440u},
    {"view_matrix", "client.dll", "48 8D 0D ? ? ? ? 48 C1 E0 06", 3u, 0x9619e0u, 0x3cb4dau},
    {"generate_primitives", "scenesystem.dll", "48 8D 05 ? ? ? ? 48 89 07 48 8B 7C 24 48", 3u, 0x9619e8u, 0x3cb574u},
    {"light_scene_object", "scenesystem.dll", "E8 ? ? ? ? 44 0F 28 5C 24 60", 1u, 0x961cf0u, 0x3cb9c2u},
    {"light_data_queue", "scenesystem.dll", "48 8B 05 ? ? ? ? 48 C1 E1 04", 3u, 0x961ce0u, 0x3cba8cu},
    {"is_glowing", "client.dll", "00 00 48 8B EA 48 8B F9 E8 ? ? ? ? 45 33 F6 84 C0", 8u, 0x961a00u, 0x3cbb29u},
    {"get_glow_color", "client.dll", "E8 ? ? ? ? F3 0F 10 BE ? ? ? ? 48 8B CF", 1u, 0x961a08u, 0x3cbbecu},
    {"create_move", "client.dll", "FF FF FF FF 48 8D 05 ? ? ? ? 48 89 0D ? ? ? ?", 4u, 0x961a28u, 0x3cbfe7u},
    {"csgo_input", "client.dll", "84 C0 74 0C 48 8D 0D ? ? ? ? E8 ? ? ? ?", 7u, 0x961a38u, 0x3cc0beu},
    {"predicted_commands", "client.dll", "48 8D 0D ? ? ? ? 48 89 7C 24 28 48 89 74 24 30 48 89 6C 24 38 E8", 3u, 0x961fd8u, 0x3cc417u},
    {"global_vars", "client.dll", "48 8B 05 ? ? ? ? 44 8B 40 44", 3u, 0x961a50u, 0x3cc6ddu},
    {"prediction_state", "client.dll", "48 8B 0D ? ? ? ? 33 D2 8B 5B 38", 3u, 0x961a58u, 0x3cc777u},
    {"prediction_seed", "client.dll", "8B 3D ? ? ? ? 48 8B 03 48 8B CB", 2u, 0x961a60u, 0x3cc811u},
    {"simulation_player", "client.dll", "4C 39 0D ? ? ? ? 41 0F 94 C7", 3u, 0x961a68u, 0x3cc8abu},
    {"prediction_player", "client.dll", "48 89 05 ? ? ? ? 48 8D 15 ? ? ? ? 83 FD 03", 3u, 0x961a70u, 0x3cc945u},
    {"prediction_setup_move", "client.dll", "45 8B 40 44 E8 ? ? ? ? 48 8B 07 4D 8B C6", 4u, 0x961a88u, 0x3ccd18u},
    {"prediction_process_movement", "client.dll", "45 0F B6 CC 4D 8B C6 49 8B D5 48 8B CF 48 8B D8 E8 ? ? ? ?", 16u, 0x961a90u, 0x3ccddbu},
    {"prediction_finish_move", "client.dll", "E8 ? ? ? ? 48 8B 87 98 01 00 00 48 8D 9F", 1u, 0x961a98u, 0x3cce9eu},
    {"None", "client.dll", "48 8B 05 ? ? ? ? 48 85 C0 74 71", 3u, 0x961ab0u, 0x3cd073u},
    {"main_menu", "client.dll", "48 8B 05 ? ? ? ? EB 07 48 8B 05 ? ? ? ? 48 85 C0", 3u, 0x961ab8u, 0x3cd10du},
    {"global_popups", "client.dll", "48 89 3D ? ? ? ? 48 8B 4F 08 48 8B 01 FF 50 78 48 8B 4F 08 48 8D 15", 3u, 0x961ac0u, 0x3cd1a7u},
    {"inventory_manager", "client.dll", "E8 ? ? ? ? 48 8B D7 48 8B C8 4C 8B 00 41 FF 90 ? ? ? ? 48 8B CF", 1u, 0x961ad8u, 0x3cd467u},
    {"spawn_entity_system", "client.dll", "48 8B C4 55 41 56 48 8D 68 98 48 81 EC 58 01 00 00", 34u, 0x961b38u, 0x3ce0fau},
    {"spawn_manager", "client.dll", "48 8B C4 55 41 56 48 8D 68 98 48 81 EC 58 01 00 00", 614u, 0x961b40u, 0x3ce1adu},
    {"weapon_calculate_spread", "client.dll", "28 F3 44 0F 11 44 24 20 E8 ? ? ? ? 48 8D 85 B0 00 00 00", 8u, 0x961ca8u, 0x3d1165u},
    {"get_aim_punch", "client.dll", "48 8D 54 24 20 E8 ? ? ? ? F3 0F 10 15 ? ? ? ? F3 0F 10 44 24 20", 5u, 0x961cc8u, 0x3d1228u},
    {"set_shader_param", "client.dll", "BA 0E C4 90 FF 66 0F 7F 45 ? 48 8D 8D ? ? ? ? E8", 17u, 0x961d28u, 0x3d12ebu},
    {"set_postprocess_vec", "engine2.dll", "E8 ? ? ? ? 44 0F 28 94 24", 1u, 0x961d30u, 0x3d13aeu},
    {"frame_input_ring", "engine2.dll", "48 8D 05 ? ? ? ? 0F 10 04 C8", 3u, 0x962018u, 0x3d1a15u},
    {"frame_input_index", "engine2.dll", "48 63 15 ? ? ? ? 83 FA 0A 7D 61", 3u, 0x962020u, 0x3d1aafu},
    {"get_interp_amount", "client.dll", "E8 ? ? ? ? 41 8B 96 68 03 00 00", 1u, 0x962028u, 0x3d1b49u},
    {"set_voice_data", "client.dll", "E8 ? ? ? ? 33 D2 48 8D 4D ? FF 15 ? ? ? ? 4C 39 65", 1u, 0x961d40u, 0x3d1c0bu},
    {"composite_make_container", "client.dll", "48 89 5C 24 20 48 89 54 24 10 56 57 41 54 41 55 41 57 48 83 EC 20", 0u, 0x961e40u, 0x3d3d4eu},
    {"composite_add_container", "client.dll", "48 89 6C 24 18 48 89 7C 24 20 41 56 48 83 EC 20 48 63 29 4C 8B F2 48 8B F9 3B 69 10 0F 85 ? ? ? ? F7 41 14 00 00 00 40 0F 85 ? ? ? ? 8B 49 10 48 89 5C 24 30 48 89 74 24 38 81 F9 FE FF FF 7F 7E ? BA 01 00 00 00 FF 15 ? ? ? ? 8B 4F 10 41 B9 38 01 00 00", 0u, 0x961e48u, 0x3d3d6fu},
    {"composite_free_container", "client.dll", "40 53 48 83 EC 20 48 89 6C 24 30 48 8B D9 48 89 74 24 38 8B B1 20 01 00 00 83 EE 01", 0u, 0x961e50u, 0x3d3d90u},
    {"regenerate_weapon_skins", "client.dll", "48 83 EC ? E8 ? ? ? ? 48 85 C0 0F 84 ? ? ? ? 48 8B 10", 0u, 0x961e58u, 0x3d3db1u},
    {"set_attribute", "client.dll", "40 53 48 83 EC 20 48 8B D9 48 81 C1 08 02 00 00", 0u, 0x961e90u, 0x3d3fa0u},
    {"invalidate_description", "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC 20 48 8D B9 ? ? ? ? 48 8B F1", 0u, 0x961ea0u, 0x3d40c5u},
    {"add_nametag_entity", "client.dll", "40 55 53 56 48 8D AC 24 ? ? ? ? 48 81 EC ? ? ? ? 48 8B DA 48 8B F1 48 85 C9 75", 0u, 0x961ea8u, 0x3d40e6u},
    {"add_stattrak_entity", "client.dll", "48 89 5C 24 ? 55 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 ? 48 81 EC 40 01 00 00 48 8B DA", 0u, 0x961eb0u, 0x3d4107u},
    {"set_mesh_group_mask", "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 48 8D 99 ? ? ? ? 48 8B 71", 0u, 0x961eb8u, 0x3d4128u},
    {"get_viewmodel", "client.dll", "40 53 48 83 EC 20 48 8B D9 E8 ? ? ? ? 48 83 BB 88 03 00 00", 0u, 0x961ec0u, 0x3d4149u},
    {"get_model_path", "client.dll", "48 89 5C 24 10 56 48 83 EC 20 48 8B 1D ? ? ? ?", 0u, 0x961ec8u, 0x3d416au},
    {"add_keychain_entity", "client.dll", "44 88 44 24 ? 48 89 54 24 ? 48 89 4C 24 ? 55", 0u, 0x961ed8u, 0x3d41b2u},
    {"remove_keychain_entity", "client.dll", "48 83 EC 28 48 85 C9 0F 84 ? ? ? ? 48 8B 51 10 8B 42 30 0F BA E0 0B 73 07 C1 E8 06 24 01 EB 26", 0u, 0x961ee0u, 0x3d41d3u},
    {"hud_addon_map", "client.dll", "48 8D 15 ? ? ? ? 48 81 C1 ? ? ? ? 45 33 C9 41 B8 2A 27 A5 0A", 10u, 0x961ee8u, 0x3d41f4u},
    {"composite_owner", "client.dll", "48 8D 8E ? ? ? ? 48 8D 05 ? ? ? ? 48 89 86 ? ? ? ? E8 ? ? ? ? 48 8D 05 ? ? ? ? 48 89 06", 3u, 0x961eecu, 0x3d4222u},
    {"mouse_trace_target", "client.dll", "48 8B 05 ? ? ? ? 8B 48 04 89 0D ? ? ? ? 48 89 15", 10u, 0x961ef0u, 0x3d4250u},
    {"set_bodygroup", "client.dll", "85 D2 0F 88 ? ? ? ? 55 56 57", 0u, 0x961f08u, 0x3d42c2u},
    {"body_group_commit", "client.dll", "48 8B C4 55 48 8B EC 48 83 EC 70 48 89 58 10 48 89 70 18", 0u, 0x961f10u, 0x3d42e3u},
    {"set_material_group", "client.dll", "3B 91 ? ? ? ? 74 24 89 91 ? ? ? ? 48 8B 81", 0u, 0x961f18u, 0x3d4304u},
    {"reflect_weapon_state", "client.dll", "40 55 53 57 41 56 41 57 48 8D 6C 24 C9 48 81 EC A0 00 00 00 48 8D 05", 0u, 0x961f20u, 0x3d4325u},
    {"level_init", "client.dll", "48 89 74 24 ? 57 48 83 EC 30 48 8B 0D ? ? ? ? 48 8B FA 45 33 C9 48 8D 15 ? ? ? ? 45 33 C0 48 8B 01 FF 50 30", 0u, 0x961f30u, 0x3d436au},
    {"level_shutdown", "client.dll", "48 83 EC ? 48 8B 0D ? ? ? ? 48 8D 15 ? ? ? ? 45 33 C9 45 33 C0 48 8B 01 FF 50 30 48 85 C0 74 ? 48 8B 0D ? ? ? ? 48 8B D0 4C 8B 01 41 FF 50 40 48 83 C4", 0u, 0x961f38u, 0x3d438bu},
    {"trace_ray", "client.dll", "48 89 54 24 ? 48 89 4C 24 ? 55 53 56 57 41 54 41 56 41 57 48 8D AC 24 ? ? ? ? B8 ? ? 00 00 E8", 0u, 0x961f48u, 0x3d43e2u},
    {"trace_filter_init", "client.dll", "48 89 5C 24 ? 48 89 74 24 ? 57 48 83 EC ? 0F B6 41 ? 33 FF 24", 0u, 0x961f50u, 0x3d4403u},
    {"point_contents", "client.dll", "48 83 EC 38 F3 0F 10 15 ? ? ? ? 44 88 4C 24 20 4D 8B C8 E8", 0u, 0x961f58u, 0x3d4424u},
    {"trace_bullet_data_init", "client.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 57 41 56 41 57 48 83 EC ? F2 0F 10 02 4D 8D 71 08", 0u, 0x961f60u, 0x3d4445u},
    {"trace_bullet", "client.dll", "40 53 57 41 56 48 83 EC 50 8B 84 24", 0u, 0x961f68u, 0x3d4466u},
    {"bullet_trace_build", "client.dll", "48 8B C4 48 89 58 10 4C 89 48 20 55 56 57 41 54 41 55 41 56 41 57 48 8D A8 18 FF FF FF 48 81 EC", 0u, 0x961f70u, 0x3d4487u},
    {"bullet_trace_rebuild", "client.dll", "40 55 56 41 54 41 55 41 56 48 8B EC 48 81 EC 80 00 00 00 4C 8D A9 20 1C", 0u, 0x961f78u, 0x3d44a8u},
    {"bullet_penetration", "client.dll", "48 8B C4 44 89 48 20 48 89 50 10 48 89 48 08 55 57 41 57 48 8D A8 78 FE FF FF 48 81 EC 70 02 00", 0u, 0x961f80u, 0x3d44c9u},
    {"hitboxes_and_transforms", "client.dll", "48 89 74 24 18 48 89 7C 24 20 41 56 48 83 EC 20 48 8B F9 41 8B C1", 0u, 0x961f88u, 0x3d44eau},
    {"transform_blend", "client.dll", "48 89 5C 24 08 48 89 74 24 10 57 48 81 EC E0 00 00 00 48 8B F2 0F 29 B4 24 D0 00 00 00 41 8B 10 0F 28 F3 49 8B D8 48 8B F9 E8", 0u, 0x961f90u, 0x3d450bu},
    {"shoot_position_at", "client.dll", "48 89 5C 24 18 48 89 6C 24 20 56 57 41 56 48 83 EC 60 44 8B 92 ? ? ? ?", 0u, 0x961f98u, 0x3d452cu},
    {"aim_punch_decay", "client.dll", "48 8B C4 48 89 58 18 48 89 48 08 55 56 57 41 54 41 55 41 56 41 57 48 8D A8 28 FF FF FF", 0u, 0x962030u, 0x3d454du},
    {"weapon_recoil", "client.dll", "48 89 5C 24 10 55 56 41 56 48 83 EC 60 4D 8B F0 8B EA 48 8B D9 E8 ? ? ? ? 48 8B F0 48 85 C0 0F 84 ? ? ? ? 4C 8B 0B 48 8B CB", 0u, 0x962038u, 0x3d456eu},
    {"taser_trace", "client.dll", "40 55 53 57 41 56 41 57 48 8D AC 24 10 FF FF FF 48 81 EC F0 01 00 00 4D 8B F1 4D 8B F8 48 8B DA E8 ? ? ? ? 48 8B F8 48 85 C0 75 0F", 0u, 0x962040u, 0x3d458fu},
    {"smoke_line_density", "client.dll", "48 8B C4 55 53 56 41 55 41 57 48 8D 68 A8 48 81 EC 30 01 00 00 0F 29 78 A8 0F 57 FF 44 0F 29 48 88 49 8B F0 4C 8B EA 4C 8B F9 4D 85 C0 74 ? F2 0F 10 02 F2 41 0F 11 00 8B 42 08 41 89 40 08 48 8B 1D", 0u, 0x962048u, 0x3d45b0u},
    {"use_cone", "client.dll", "40 53 48 83 EC 20 48 83 79 38 00 48 8B D9 75 05 E8 ? ? ? ? 48 8B 5B 38 48 85 DB 74 57 48 8B 05 ? ? ? ? 80 78 58 00", 0u, 0x962050u, 0x3d45d1u},
    {"find_use_entity", "client.dll", "40 55 56 41 55 48 8D AC 24 F0 FE FF FF 48 81 EC 10 02 00 00 48 83 79 38 00 48 8B F1 0F 29 B4 24 E0 01 00 00 0F 28 F1 75 05", 0u, 0x962058u, 0x3d45f2u},
    {"use_target_info", "client.dll", "48 89 5C 24 08 48 89 6C 24 18 56 57 41 56 48 83 EC 40 49 8B F8 48 8B DA 48 8B E9 48 85 D2 0F 84 ? ? ? ? 45 33 F6 4C 8D 0D ? ? ? ?", 0u, 0x962060u, 0x3d4613u},
    {"use_target_check", "client.dll", "48 8B C4 48 89 58 08 48 89 70 18 55 57 41 54 41 56 41 57 48 8D A8 F8 FE FF FF 48 81 EC E0 01 00 00 0F 29 70 C8 4D 8B F1", 0u, 0x962068u, 0x3d4634u},
    {"particle_create", "client.dll", "4C 8B DC 53 48 81 EC 90 00 00 00 F2 0F 10 05", 0u, 0x962088u, 0x3d46f8u},
    {"particle_set_control_point", "client.dll", "48 83 EC 58 F3 41 0F 10 51 04 F3 41 0F 10 09 F3 41 0F 10 59 08", 0u, 0x962090u, 0x3d4719u},
    {"particle_set_transform", "client.dll", "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 57 48 83 EC 40 48 8B F9 49 8B E9 33 C9 41 8B F0 83 FA FF", 0u, 0x962098u, 0x3d473au},
    {"particle_init_effect", "client.dll", "40 56 48 83 EC ? 41 8B F0", 0u, 0x9620a0u, 0x3d475bu},
    {"particle_destroy", "client.dll", "83 FA ? 0F 84 ? ? ? ? 41 54", 0u, 0x9620a8u, 0x3d477cu},
    {"particle_set_entity_binding", "client.dll", "41 54 41 55 41 57 48 81 EC 90 00 00 00 4D 8B F9", 0u, 0x9620b0u, 0x3d479du},
    {"view_ambient_copy", "client.dll", "48 89 5C 24 10 48 89 74 24 18 48 89 7C 24 20 55 48 8B EC 48 83 EC 40 48 8B F1 0F 57 C9", 0u, 0x9620b8u, 0x3d47beu},
    {"init_path_buffer", "client.dll", "48 89 5C 24 ? 57 48 83 EC ? 8B 41 ? 48 8D 79", 0u, 0x961d08u, 0x3d4919u},
    {"get_matrix_for_view", "client.dll", "48 8B C4 48 89 68 08 48 89 70 10 57 48 81 EC 40 01 00 00 0F 29 70 E8 49 8B F1 F3 0F 10 B2 D4 04 00 00", 0u, 0x961d18u, 0x3d493au},
    {"set_up_views", "client.dll", "48 89 5C 24 10 48 89 6C 24 18 56 57 41 56 48 81 EC B0 00 00 00 4C 8B F1 48 8D 94 24", 0u, 0x961d20u, 0x3d495bu},
    {"resource_precache", "resourcesystem.dll", "40 53 55 57 48 81 EC 80 00 00 00", 0u, 0x961d10u, 0x3d497cu},
    {"get_resource_view", "rendersystemdx11.dll", "48 89 5C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 48 89 4C 24 ? 55 41 54 41 55 41 56 41 57 48 8D 6C 24 ? 48 81 EC ? ? ? ? 33 FF 4D 0F BE F8 89 7D ? 45 0F B6 E1 4C 8B 2D", 0u, 0x961cf8u, 0x3d499du},
    {"kv3_alloc", "tier0.dll", "40 53 48 83 EC 30 80 FA 06 0F B6 C2 41 B9 16", 0u, 0x9620e0u, 0x3d4a5du},
    {"kv3_destroy", "tier0.dll", "40 57 41 57 48 83 EC 38 4C 8B 01 44 8B FA 49 8B C0 48 8B F9 48 C1 E8 02", 0u, 0x9620e8u, 0x3d4a7eu},
    {"material_create", "materialsystem2.dll", "48 89 5C 24 ? 48 89 6C 24 ? 48 89 74 24 ? 48 89 7C 24 ? 41 56 48 81 EC ? ? ? ? 48 8B 05 ? ? ? ? 48 8B F2", 0u, 0x9620f0u, 0x3d4a9fu},
    {"material_copy", "materialsystem2.dll", "48 89 5C 24 ? 56 57 41 56 48 81 EC ? ? ? ? 4D 8B F0 48 8B FA 4D 85 C9", 0u, 0x9620f8u, 0x3d4ac0u},
    {"prepare_scene_material", "materialsystem2.dll", "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 30 48 8B 59 20", 0u, 0x962180u, 0x3d4ae1u},
    {"draw_flash_effect", "client.dll", "85 D2 0F 88 ? ? ? ? 48 89 4C 24 ? 55 56", 0u, 0x962100u, 0x3d4b02u},
    {"render_scope", "client.dll", "48 8B C4 53 57 48 83 EC 68 48 8B FA", 0u, 0x962108u, 0x3d4b23u},
    {"first_person_pawn", "client.dll", "48 83 EC 28 FF 15 ? ? ? ? 84 C0 74 ? 33 C9 E8 ? ? ? ? 8B 05 ? ? ? ? 33 D2 83 F8 FF", 0u, 0x962110u, 0x3d4b44u},
    {"spectator_command", "client.dll", "40 53 48 83 EC 20 83 B9 38 04 00 00 00 48 8B D9 0F 84 ? ? ? ? 33 C9 48 89 7C 24 40 E8", 0u, 0x962118u, 0x3d4b65u},
    {"event_listener_register", "engine2.dll", "48 8B C4 55 53 41 56 48 8D 68 B9 48 81 EC 90 00 00 00 48 83 7D 6F 00 4C 8B F2 48 8B D9", 0u, 0x962120u, 0x3d4b86u},
    {"event_listener_unregister", "engine2.dll", "4D 85 C0 0F 84 ? ? ? ? 48 89 5C 24 10 4C 89 44 24 18 56 48 83 EC 20 48 8B F2 48 89 7C 24 30 48 8B D9", 0u, 0x962128u, 0x3d4ba7u},
    {"render_start_call", "client.dll", "FF 90 20 03 00 00 48 8B 0D ? ? ? ? 48 8B 01 FF 50 20 E8", 0u, 0x962130u, 0x3d4bc8u},
    {"set_render_alpha", "client.dll", "40 53 48 83 EC 20 48 8B D9 38 91 ? ? ? ? 74 ? 88 91 ? ? ? ? 48 8B 89", 0u, 0x962138u, 0x3d4bf2u},
    {"update_fov_sensitivity", "client.dll", "48 89 6C 24 ? 48 89 74 24 ? 57 48 83 EC 30 48 8B B9 ? ? ? ? 48 8B F1 48 8B CF 48 89 5C 24", 0u, 0x962158u, 0x3d4cb4u},
    {"node_setup_bones", "client.dll", "E8 ? ? ? ? 8B 85 2C 85 01 00", 1u, 0x962160u, 0x3d4cd5u},
    {"node_set_skeleton", "client.dll", "E8 ? ? ? ? 40 84 ED 74 17", 1u, 0x962168u, 0x3d4d97u},
    {"get_view_angles", "client.dll", "8B 0D ? ? ? ? 8B D3 E8 ? ? ? ? F2 0F 10 00", 8u, 0x962170u, 0x3d4e59u},
    {"render_decals", "client.dll", "41 B0 01 48 8B D7 49 8B CD E8", 9u, 0x962178u, 0x3d4f1cu},
    {"string_copy", "client.dll", "E8 ? ? ? ? 0F 10 45 88", 1u, 0x962188u, 0x3d4fdfu},
    {"subtick_move_alloc", "client.dll", "48 8B 54 CA 08 8D 41 01 89 47 08 EB 16 48 8B 0F E8 ? ? ? ? 48 8B D0 48 8B CF", 16u, 0x962198u, 0x3d51a5u},
    {"utl_vector_push", "client.dll", "E8 ? ? ? ? 4C 8B D0 45 8B 4A 10", 1u, 0x9621a8u, 0x3d527au},
    {"icon_generator", "client.dll", "48 8B 0D ? ? ? ? 48 89 44 24 20 E8 ? ? ? ? 48 8B F8 EB", 3u, 0x9621b0u, 0x3d5344u},
};

inline constexpr unsigned kPatternCount = 108u;

struct HookEntry {
    const char* name;
    uint32_t target_global;
    uint32_t detour;
    uint32_t context;
    uint32_t call_site;
};

inline constexpr HookEntry kHooks[] = {
    {"get_raw_input_data", 0xcd1e38u, 0x1cd6d0u, 0xcd1e70u, 0x1cf783u},
    {"get_raw_input_buffer", 0xcd1b50u, 0x1cd790u, 0xcd1b68u, 0x1cf7b8u},
    {"is_glowing", 0x961a00u, 0x1c83a0u, 0xcd1b30u, 0x1cf7f4u},
    {"get_glow_color", 0x961a08u, 0x1c8450u, 0xcd1ab0u, 0x1cf830u},
    {"create_move", 0x961a28u, 0x1c8650u, 0xcd1b90u, 0x1cf86cu},
    {"input_view_sync", 0x961a30u, 0x1c8550u, 0xcd1b00u, 0x1cf8a8u},
    {"generate_primitives", 0x9619e8u, 0x1cd530u, 0xcd1a78u, 0x1cf8e4u},
    {"generate_model_primitives", 0x9619f0u, 0x1cd5f0u, 0xcd1ad0u, 0x1cf920u},
    {"draw_scene_object", 0x961cd0u, 0x1c9380u, 0xcd1b58u, 0x1cf955u},
    {"draw_scene_object_array", 0x961cd8u, 0x1c9530u, 0xcd1b10u, 0x1cf97fu},
    {"set_shader_param", 0x961d28u, 0x1c95a0u, 0xcd1be8u, 0x1cf9a9u},
    {"setup_fog", 0x961dd0u, 0x1c9560u, 0xcd1af8u, 0x1cf9d3u},
    {"set_postprocess_vec", 0x961d30u, 0x1c95f0u, 0xcd1ae0u, 0x1cf9fdu},
    {"draw_skybox_array", 0x961ce8u, 0x1c96c0u, 0xcd1a58u, 0x1cfa27u},
    {"light_scene_object", 0x961cf0u, 0x1c97f0u, 0xcd1a50u, 0x1cfa51u},
    {"get_resource_view_a", 0x961cf8u, 0x1cd3f0u, 0xcd1b40u, 0x1cfa7bu},
    {"get_resource_view_b", 0x961d00u, 0x1cd490u, 0xcd1b48u, 0x1cfaa5u},
    {"should_draw_crosshair", 0x961d48u, 0x1c9b10u, 0xcd1bb0u, 0x1cfacfu},
    {"should_draw_viewmodel", 0x961d50u, 0x1c9ad0u, 0xcd1bd0u, 0x1cfaf9u},
    {"net_populate_quality", 0x961d68u, 0x1c9950u, 0xcd1a28u, 0x1cfb23u},
    {"net_serialize_acks", 0x961d70u, 0x1c9a20u, 0xcd1ac8u, 0x1cfb4du},
    {"preview_panel_think", 0x961d78u, 0x1c9a90u, 0xcd1e50u, 0x1cfb77u},
    {"trace_bullet", 0x961f68u, 0x1c9a40u, 0xcd1b38u, 0x1cfba1u},
    {"vote_start", 0x961d98u, 0x1c9840u, 0xcd1a98u, 0x1cfbcbu},
    {"vote_pass", 0x961da0u, 0x1c9890u, 0xcd1e18u, 0x1cfbf5u},
    {"vote_failed", 0x961da8u, 0x1c98d0u, 0xcd1ba0u, 0x1cfc1fu},
    {"call_vote_failed", 0x961db0u, 0x1c9910u, 0xcd1ab8u, 0x1cfc49u},
    {"frame_stage_notify", 0x961df8u, 0x1ca640u, 0xcd1be0u, 0x1cfc73u},
    {"pet_item_id", 0x961af8u, 0x1c9db0u, 0xcd1e08u, 0x1cfc9du},
    {"pet_anim_event", 0x961c78u, 0x1ca070u, 0xcd1bc0u, 0x1cfcc7u},
    {"sound_start_message", 0x961c70u, 0x1ca2b0u, 0xcd1a30u, 0x1cfcf1u},
    {"overlay_box", 0x961c88u, 0x1ca420u, 0xcd1a70u, 0x1cfd69u},
    {"reflect_weapon_state", 0x961f20u, 0x2242b0u, 0xca0108u, 0x1cfd93u},
    {"find_item_view", 0x961b00u, 0x1ca5d0u, 0xcd1a80u, 0x1cfdbdu},
    {"send_move_packet", 0x961d38u, 0x1ca4b0u, 0xcd1a08u, 0x1cfde7u},
    {"composite_append", 0x961e28u, 0x1ccb50u, 0xcd19e0u, 0x1cfe11u},
    {"composite_add_container", 0x961e48u, 0x1ccb90u, 0xcd1e28u, 0x1cfe3bu},
    {"regenerate_weapon_skin", 0x961e60u, 0x1ccc20u, 0xcd19f8u, 0x1cfe65u},
    {"composite_request", 0x961e60u, 0x1ccbc0u, 0xcd1a38u, 0x1cff38u},
    {"get_viewmodel_offsets", 0x961db8u, 0x1cce10u, 0xcd1b60u, 0x1cff9bu},
    {"calc_viewmodel", 0x961dc0u, 0x1ccec0u, 0xcd1bb8u, 0x1cffc5u},
    {"viewmodel_fov", 0x961dc8u, 0x1ccf70u, 0xcd19f0u, 0x1cffefu},
    {"viewmodel_offsets", 0x961de8u, 0x1cd000u, 0xcd19d8u, 0x1d0019u},
    {"panel_position", 0x961ac8u, 0x3bc210u, 0xca0948u, 0x1d0043u},
    {"level_init", 0x961f30u, 0x1cb5f0u, 0xcd1e68u, 0x1d006du},
    {"run_command", 0x961ff8u, 0x1cb880u, 0xcd1ad8u, 0x1d0097u},
    {"send_predicted_command", 0x961fe8u, 0x875d0u, 0xca0048u, 0x1d00c1u},
    {"nl_cmd_prepare", 0xcfa128u, 0x26a170u, 0xca0118u, 0x1d0134u},
    {"nl_signon", 0xcfa198u, 0x26afa0u, 0xca0120u, 0x1d0163u},
    {"nl_packet_entities", 0xcfa198u, 0x26aa30u, 0xca0110u, 0x1d01b1u},
    {"nl_packet_queue", 0xcfa178u, 0x26a9a0u, 0xca0128u, 0x1d021du},
    {"level_shutdown", 0x961f38u, 0x1cc690u, 0xcd1ba8u, 0x1d0247u},
    {"service_read", 0x962070u, 0x1cbf90u, 0xcd1e48u, 0x1d0271u},
    {"set_up_views", 0x961d20u, 0x1cd060u, 0xcd1bf0u, 0x1d029bu},
    {"get_matrix_for_view", 0x961d18u, 0x1cd2b0u, 0xcd1a20u, 0x1d02c5u},
    {"draw_flash_effect", 0x962100u, 0x1cc320u, 0xcd1a68u, 0x1d02efu},
    {"render_scope", 0x962108u, 0x1cc380u, 0xcd1aa8u, 0x1d0319u},
    {"first_person_pawn", 0x962110u, 0x1cc360u, 0xcd1e60u, 0x1d0343u},
    {"override_view", 0x962150u, 0x1cc4e0u, 0xcd1a40u, 0x1d036du},
    {"update_fov_sensitivity", 0x962158u, 0x1cc560u, 0xcd1b08u, 0x1d0397u},
    {"render_decals", 0x962178u, 0x1cc590u, 0xcd1a88u, 0x1d03c1u},
    {"prepare_scene_material", 0x962180u, 0x1cc5c0u, 0xcd1bd8u, 0x1d03ebu},
};

inline constexpr unsigned kHookCount = 62u;

struct InterfaceEntry {
    const char* module;
    const char* interface_name;
    uint32_t global_rva;
};

inline constexpr InterfaceEntry kInterfaces[] = {
    {"engine2.dll", "Source2EngineToClient001", 0xcf9f78u},
    {"resourcesystem.dll", "ResourceSystem013", 0x0u},
    {"particles.dll", "ParticleSystemMgr003", 0xca0020u},
    {"meshsystem.dll", "MeshSystem001", 0xcd0120u},
    {"client.dll", "Source2ClientPrediction001", 0xcd0108u},
    {"panorama.dll", "PanoramaUIEngine001", 0x11150a0u},
    {"tier0.dll", "VEngineCvar007", 0x11160f0u},
    {"localize.dll", "Localize_001", 0xcfc838u},
    {"scenesystem.dll", "SceneSystem_002", 0xcd11d0u},
    {"materialsystem2.dll", "VMaterialSystem2_001", 0xce2030u},
    {"soundsystem.dll", "SoundOpSystem001", 0xcecb68u},
    {"worldrenderer.dll", "WorldRendererMgr001", 0xcf9f10u},
    {"engine2.dll", "Source2ClientPrediction001", 0xcfa1a0u},
    {"engine2.dll", "EngineServiceMgr001", 0xcfa1d8u},
    {"networksystem.dll", "NetworkMessagesVersion001", 0xcfa7c0u},
    {"", "Localize_001", 0xcfc838u},
    {"", "SchemaSystem_001", 0x11089f0u},
};

inline constexpr unsigned kInterfaceCount = 17u;

} // namespace sdk::data
