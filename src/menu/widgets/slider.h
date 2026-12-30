#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
bool slider(const char* id, const ImRect& rect, float* value, float min, float max);
}
