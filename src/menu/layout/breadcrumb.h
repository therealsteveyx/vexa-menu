#pragma once

#include "imgui.h"

namespace vexa::menu
{
void breadcrumb(ImDrawList* dl, const ImVec2& top_left, float height, const char* parent,
                const char* current);
}
