#pragma once

#include "menu/data/features.h"

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
void radar_preview(ImDrawList* dl, const ImRect& rect, const features::radar_settings& radar,
                   ImU32 enemy);
}
