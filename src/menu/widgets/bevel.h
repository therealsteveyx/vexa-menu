#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
void raised(ImDrawList* dl, const ImRect& rect, float rounding,
            ImDrawFlags corners = ImDrawFlags_RoundCornersAll);
void inset(ImDrawList* dl, const ImRect& rect);
}
