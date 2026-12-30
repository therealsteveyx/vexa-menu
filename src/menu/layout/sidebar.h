#pragma once

#include "menu/data/strings.h"
#include "menu/layout/tab_bar.h"

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
int sidebar(const ImRect& rect, tab current);
text page_label(tab current, int page);
}
