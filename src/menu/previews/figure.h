#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu::figure
{
struct view
{
    ImVec2 origin;
    float scale;

    ImVec2 at(const ImVec2& p) const
    {
        return origin + p * scale;
    }
};

inline constexpr ImVec2 k_head{150.f, 80.f};

inline constexpr ImVec2 k_bones[][2] = {
    {{150.f, 84.f}, {150.f, 120.f}},  {{150.f, 120.f}, {150.f, 190.f}},
    {{150.f, 108.f}, {179.f, 114.f}}, {{179.f, 114.f}, {190.f, 160.f}},
    {{190.f, 160.f}, {198.f, 205.f}}, {{150.f, 108.f}, {121.f, 114.f}},
    {{121.f, 114.f}, {110.f, 160.f}}, {{110.f, 160.f}, {102.f, 205.f}},
    {{150.f, 190.f}, {163.f, 204.f}}, {{163.f, 204.f}, {167.f, 262.f}},
    {{167.f, 262.f}, {167.f, 302.f}}, {{150.f, 190.f}, {137.f, 204.f}},
    {{137.f, 204.f}, {133.f, 262.f}}, {{133.f, 262.f}, {133.f, 302.f}},
};

view fit(const ImRect& rect);
void draw(ImDrawList* dl, const view& v);
ImU32 body_color();
bool contains(const ImVec2& p);
void fill_region(ImDrawList* dl, const view& v, const ImRect& region, ImU32 col);
}
