#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
ImDrawList* begin_popover();
void end_popover(float t);
void popover_panel(ImDrawList* dl, const ImRect& rect, float rounding);
bool clicked_outside(const ImRect& panel, const ImRect& trigger, int opened_frame);
void draw_popovers(ImDrawList* dl);
}
