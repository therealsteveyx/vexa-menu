#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
bool bone_picker(ImDrawList* dl, const ImRect& rect, unsigned* bones);
}
