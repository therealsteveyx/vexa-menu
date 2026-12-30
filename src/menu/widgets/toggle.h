#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
inline constexpr float k_toggle_w = 32.f;
inline constexpr float k_toggle_h = 18.f;

bool toggle(const char* id, const ImVec2& top_left, bool* value);
}
