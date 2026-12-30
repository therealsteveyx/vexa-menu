#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
inline constexpr float k_keybind_h = 22.f;

bool keybind(const char* id, const ImVec2& top_right, ImGuiKey* key);
bool keybind_listening();
}
