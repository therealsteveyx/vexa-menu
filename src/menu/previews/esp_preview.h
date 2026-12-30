#pragma once

#include "menu/data/features.h"

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
void esp_preview(ImDrawList* dl, const ImRect& rect, const features::players_esp& esp);
}
