#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
inline ImGuiID claim_item(const char* id, const ImRect& rect)
{
    const ImGuiID item_id = ImGui::GetCurrentWindow()->GetID(id);
    ImGui::SetCursorScreenPos(rect.Min);
    ImGui::ItemSize(ImVec2(0.f, 0.f));
    ImGui::ItemAdd(rect, item_id);
    return item_id;
}
}
