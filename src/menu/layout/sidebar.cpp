#include "menu/layout/sidebar.h"

#include "core/product_info.h"
#include "menu/widgets/item.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/runtime.h"
#include "ui/theme.h"

#include <span>

namespace vexa::menu
{
namespace
{
constexpr float k_top = 10.f;
constexpr float k_row = 32.f;
constexpr float k_pad_x = 16.f;
constexpr float k_text_size = 13.f;
constexpr float k_version_size = 12.f;
constexpr float k_version_bottom = 14.f;
constexpr int k_tab_count = 4;

constexpr text k_aimbot[] = {text::page_general, text::page_targeting};
constexpr text k_visuals[] = {text::page_players, text::page_world, text::page_radar};
constexpr text k_misc[] = {text::page_movement, text::page_other};
constexpr text k_config[] = {text::page_configs, text::page_settings};

std::span<const text> pages(tab current)
{
    switch (current)
    {
    case tab::aimbot:
        return k_aimbot;
    case tab::visuals:
        return k_visuals;
    case tab::misc:
        return k_misc;
    case tab::config:
        return k_config;
    }
    return {};
}

int g_active[k_tab_count] = {};

void draw_version(ImDrawList* dl, const ImRect& rect)
{
    char label[48];
    ImFormatString(label, IM_ARRAYSIZE(label), "%s %s", tr(text::version), product_info::k_version);
    ImFont* f = font_medium(k_version_size);
    draw_text(dl, f,
              ImVec2(rect.Min.x + px(k_pad_x), rect.Max.y - px(k_version_bottom) - f->LegacySize),
              c_muted_foreground, label);
}
}

text page_label(tab current, int page)
{
    return pages(current)[page];
}

int sidebar(const ImRect& rect, tab current)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImDrawList* dl = window->DrawList;
    const float dt = ImGui::GetIO().DeltaTime;
    ImFont* f = font_medium(k_text_size);
    const std::span<const text> entries = pages(current);
    int& active = g_active[static_cast<int>(current)];

    ImGui::PushID(static_cast<int>(current));
    float y = rect.Min.y + px(k_top);
    for (int i = 0; i < static_cast<int>(entries.size()); i++)
    {
        const ImRect row(ImVec2(rect.Min.x, y), ImVec2(rect.Max.x, y + px(k_row)));
        y += px(k_row);

        ImGui::PushID(i);
        const ImGuiID id = claim_item("page", row);
        ImGui::PopID();
        bool hovered = false, held = false;
        if (ImGui::ButtonBehavior(row, id, &hovered, &held))
            active = i;

        color_tween* ink = ui_runtime::animation_state<color_tween>(id);
        const ImU32 col = ink->update(i == active ? c_primary
                                      : hovered   ? c_foreground
                                                  : c_muted_foreground,
                                      dt, motion::k_fade);
        draw_text(
            dl, f,
            ImVec2(row.Min.x + px(k_pad_x), ImFloor(row.GetCenter().y - f->LegacySize * 0.5f)), col,
            tr(entries[i]));
    }
    ImGui::PopID();
    draw_version(dl, rect);
    return active;
}
}
