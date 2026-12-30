#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::icons
{
enum class id
{
    chevron_right,
    chevron_down,
    package,
    wrench,
    crosshair,
    eye,
    settings,
    pen_tool,
    car,
    radar,
    user,
    activity,
    move,
    camera,
    monitor,
    folder,
    save,
    download,
    plus,
    trash,
    mouse,
    keyboard,
};

void draw(id which, ImDrawList* dl, const ImVec2& top_left, float box, ImU32 col);
}
