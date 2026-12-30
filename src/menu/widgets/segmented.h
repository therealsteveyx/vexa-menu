#pragma once

#include "imgui.h"
#include "imgui_internal.h"

#include <span>

namespace vexa::menu
{
inline constexpr float k_segment_h = 26.f;

bool segmented(const char* id, const ImRect& rect, std::span<const char* const> items, int* value);
}
