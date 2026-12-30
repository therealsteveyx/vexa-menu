#include "menu/layout/columns.h"

#include "menu/style.h"
#include "ui/theme.h"

namespace vexa::menu
{
columns split_columns(const ImRect& area)
{
    const ImVec2 size((area.GetWidth() - px(style::k_group_gap)) * 0.5f, area.GetHeight());
    const ImVec2 right(area.Max.x - size.x, area.Min.y);
    return {ImRect(area.Min, area.Min + size), ImRect(right, right + size)};
}
}
