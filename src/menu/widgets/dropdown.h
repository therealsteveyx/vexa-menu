#pragma once

#include "imgui.h"
#include "imgui_internal.h"

#include <span>

namespace vexa::menu
{
inline constexpr float k_dropdown_h = 26.f;

bool dropdown(const char* id, const ImVec2& top_right, std::span<const char* const> items,
              int* value);
void draw_dropdown_panel(ImDrawList* dl);
void close_dropdown();
}
