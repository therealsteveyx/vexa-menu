#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
struct columns
{
    ImRect left;
    ImRect right;
};

columns split_columns(const ImRect& area);
}
