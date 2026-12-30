#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
inline constexpr float k_color_chip_h = 26.f;

bool color_picker(const char* id, const ImVec2& top_right, ImU32* color);
void close_color_picker();
}
