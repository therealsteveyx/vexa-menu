#pragma once

#include "ui/theme.h"

#include "imgui.h"

namespace vexa::menu::features
{
struct players_esp
{
    bool enabled = true;
    int box_type = 0;
    int box_style = 2;
    float box_thickness = 2.f;
    float max_distance = 250.f;
    bool draw_name = true;
    float name_distance = 250.f;
    bool draw_distance = true;
    bool draw_weapon = true;
    bool draw_skeleton = true;
    bool draw_head = true;
    bool health_bar = true;
    int health_bar_position = 0;
    bool snaplines = false;
    int snapline_origin = 1;
    bool visible_check = true;
    bool offscreen_arrows = false;

    ImU32 box_color = IM_COL32(0xE5, 0x48, 0x4D, 0xFF);
    ImU32 skeleton_color = IM_COL32(0xE8, 0xE8, 0xEC, 0x80);
};

inline players_esp players;

struct world_esp
{
    bool items = true;
    bool item_names = true;
    bool item_distance = false;
    float max_distance = 150.f;
    int minimum_rarity = 1;
    bool group_items = true;

    bool vehicles = true;
    bool vehicle_health = true;
    float vehicle_distance = 500.f;
};

inline world_esp world;

struct radar_settings
{
    bool enabled = true;
    int style = 0;
    float size = 240.f;
    float zoom = 1.f;
    bool rotate_with_view = true;
    bool teammates = true;
    bool names = false;
    float background_opacity = 80.f;
};

inline radar_settings radar;

struct aimbot_settings
{
    bool enabled = true;
    ImGuiKey key = ImGuiKey_MouseRight;
    int mode = 0;
    float fov = 18.f;
    float smoothing = 6.f;
    bool draw_fov = true;
    bool visible_only = true;

    unsigned bones = 1u;
    int priority = 1;
    float max_distance = 250.f;
    bool ignore_teammates = true;
    bool ignore_downed = true;
    float switch_delay = 150.f;

    bool prediction = true;
    bool recoil_control = false;
    float recoil_strength = 60.f;
    bool humanize = true;
    float humanize_amount = 30.f;
};

inline aimbot_settings aimbot;

struct movement_settings
{
    bool bunny_hop = false;
    bool auto_strafe = false;
    bool fast_stop = true;
    bool infinite_stamina = false;

    bool fov_changer = false;
    float fov = 90.f;
    bool third_person = false;
    float third_person_distance = 3.f;
    bool no_camera_shake = true;
};

inline movement_settings movement;

struct other_settings
{
    bool crosshair = false;
    int crosshair_style = 0;
    float crosshair_size = 8.f;
    bool hitmarker = true;
    bool hit_sound = false;

    bool watermark = true;
    bool fps_counter = false;
    bool spectator_list = true;
    int fps_limit = 1;
};

inline other_settings other;

struct menu_settings
{
    ImGuiKey menu_key = ImGuiKey_Insert;
    ImGuiKey unload_key = ImGuiKey_End;
    float scale = 100.f;
    ImU32 accent = c_brand;
};

inline menu_settings menu;
}
