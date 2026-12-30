#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa
{
float text_width(ImFont* f, const char* s);
void draw_text(ImDrawList* dl, ImFont* f, const ImVec2& pos, ImU32 col, const char* s);
void draw_text_blur(ImDrawList* dl, ImFont* f, const ImVec2& pos, ImU32 col, const char* s,
                    float blur);
void drop_shadow(ImDrawList* dl, const ImVec2& min, const ImVec2& max, float rounding, int layers,
                 float alpha);

int vertex_mark(const ImDrawList* dl);
void rotate_vertices(ImDrawList* dl, int first_vertex, float radians, const ImVec2& center);
void translate_vertices(ImDrawList* dl, int first_vertex, const ImVec2& offset);
void scale_vertices(ImDrawList* dl, int first_vertex, float scale, const ImVec2& center);
void fade_vertices(ImDrawList* dl, int first_vertex, float alpha);

struct color_tween
{
    ImVec4 current;
    ImVec4 from;
    ImVec4 to;
    float t = 0.f;
    bool seeded = false;

    ImU32 update(ImU32 target, float dt, float duration);
};
}
