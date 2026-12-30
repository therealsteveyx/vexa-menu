#include "app/menu_placement.h"

#include "menu/style.h"
#include "ui/theme.h"

#include "imgui_internal.h"

namespace vexa::app
{
menu_placement::menu_placement(HWND window) : window_(window) {}

ImVec2 menu_placement::update()
{
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    const ImVec2 size = px(menu::style::k_width, menu::style::k_height);
    if (!placed_)
    {
        origin_ = ImFloor(viewport->Pos + (viewport->Size - size) * 0.5f);
        placed_ = true;
    }
    if (dragging_ && !ImGui::IsMouseDown(ImGuiMouseButton_Left))
        dragging_ = false;
    if (dragging_)
        origin_ = grab_origin_ + (cursor() - grab_cursor_);
    origin_ = ImClamp(origin_, viewport->Pos,
                      ImMax(viewport->Pos, viewport->Pos + viewport->Size - size));
    return origin_;
}

void menu_placement::try_begin_drag()
{
    if (dragging_ || !ImGui::IsMouseClicked(ImGuiMouseButton_Left))
        return;
    if (!ImGui::IsWindowHovered(ImGuiHoveredFlags_AnyWindow) || ImGui::IsAnyItemHovered() ||
        ImGui::IsAnyItemActive())
        return;

    dragging_ = true;
    grab_origin_ = origin_;
    grab_cursor_ = cursor();
}

bool menu_placement::dragging() const noexcept
{
    return dragging_;
}

ImVec2 menu_placement::cursor() const
{
    POINT point{};
    ::GetCursorPos(&point);
    ::ScreenToClient(window_, &point);
    return ImVec2(static_cast<float>(point.x), static_cast<float>(point.y));
}
}
