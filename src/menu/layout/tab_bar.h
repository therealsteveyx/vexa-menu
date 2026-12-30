#pragma once

#include "menu/data/strings.h"

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
enum class tab
{
    aimbot,
    visuals,
    misc,
    config,
};

tab tab_bar(const ImRect& bar);
text tab_label(tab current);
}
