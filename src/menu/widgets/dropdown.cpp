#include "menu/widgets/dropdown.h"

#include "menu/widgets/item.h"
#include "menu/widgets/popover.h"
#include "ui/icons.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/runtime.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_trigger_min = 108.f;
constexpr float k_trigger_pad = 10.f;
constexpr float k_round = 5.f;
constexpr float k_text_size = 12.f;
constexpr float k_row_text_size = 13.f;
constexpr float k_chevron = 12.f;
constexpr float k_chevron_gap = 8.f;
constexpr float k_lit = 0.04f;
constexpr float k_panel_gap = 6.f;
constexpr float k_panel_pad = 5.f;
constexpr float k_panel_round = 8.f;
constexpr float k_row_h = 30.f;
constexpr float k_row_round = 6.f;
constexpr float k_row_text_x = 10.f;
constexpr float k_row_hover = 0.06f;
constexpr float k_row_selected = 0.16f;
constexpr float k_open = 0.18f;
constexpr float k_delay = 0.05f;
constexpr float k_stagger = 0.035f;
constexpr float k_move = 0.18f;
constexpr float k_rise = 6.f;
constexpr float k_blur = 3.f;
constexpr float k_panel_rise = 4.f;
constexpr int k_max_items = 12;

struct panel_request
{
    ImRect panel;
    const char* items[k_max_items] = {};
    int count = 0;
    int value = 0;
    int hovered = -1;
};

struct dropdown_state
{
    color_tween edge;
    color_tween fill;
    motion::spring chevron{.seeded = true};
};

struct rows_result
{
    bool changed = false;
    int hovered = -1;
};

ImGuiID g_open = 0;
int g_opened_frame = -1;
bool g_exiting = false;
float g_elapsed = 0.f;
panel_request g_panel;

void set_open(ImGuiID id)
{
    if (g_open == id)
        return;
    g_exiting = id == 0;
    g_elapsed = 0.f;
    g_open = id;
}

ImRect row_rect(const ImRect& panel, int i)
{
    const float y = panel.Min.y + px(k_panel_pad) + px(k_row_h) * static_cast<float>(i);
    return ImRect(ImVec2(panel.Min.x + px(k_panel_pad), y),
                  ImVec2(panel.Max.x - px(k_panel_pad), y + px(k_row_h)));
}

ImRect trigger_rect(const ImVec2& top_right, std::span<const char* const> items)
{
    ImFont* f = font_medium(k_row_text_size);
    float widest = 0.f;
    for (const char* item : items)
        widest = ImMax(widest, text_width(f, item));
    const float w = ImMax(widest + px(k_trigger_pad) * 2.f + px(k_chevron) + px(k_chevron_gap),
                          px(k_trigger_min));
    return ImRect(ImVec2(top_right.x - w, top_right.y),
                  ImVec2(top_right.x, top_right.y + px(k_dropdown_h)));
}

ImRect panel_rect(const ImRect& trigger, int count)
{
    const float top = trigger.Max.y + px(k_panel_gap);
    return ImRect(ImVec2(trigger.Min.x, top),
                  ImVec2(trigger.Max.x, top + px(k_panel_pad) * 2.f + px(k_row_h) * count));
}

rows_result update_rows(const char* id, const ImRect& panel, int count, int* value)
{
    rows_result result;
    ImGui::PushID(id);
    for (int i = 0; i < count; i++)
    {
        const ImRect row = row_rect(panel, i);
        ImGui::PushID(i);
        const ImGuiID row_id = claim_item("row", row);
        ImGui::PopID();
        bool hovered = false, held = false;
        if (ImGui::ButtonBehavior(row, row_id, &hovered, &held))
        {
            result.changed = *value != i;
            *value = i;
            set_open(0);
        }
        if (hovered)
            result.hovered = i;
    }
    ImGui::ButtonBehavior(panel, claim_item("panel", panel), nullptr, nullptr);
    ImGui::PopID();
    return result;
}

void draw_trigger(ImDrawList* dl, dropdown_state& s, const ImRect& trigger, const char* label,
                  bool open, bool hovered)
{
    const float dt = ImGui::GetIO().DeltaTime;
    const float flip = s.chevron.to(open ? 1.f : 0.f, motion::k_spring_flip, dt);
    const ImU32 edge =
        s.edge.update(open || hovered ? c_border_strong : c_border, dt, motion::k_fade);
    const ImU32 fill = s.fill.update(open ? motion::mix(c_card, c_highlight, k_lit)
                                          : motion::mix(c_card, c_shadow, k_well),
                                     dt, motion::k_fade);
    dl->AddRectFilled(trigger.Min, trigger.Max, fill, px(k_round));
    dl->AddRect(trigger.Min, trigger.Max, edge, px(k_round), px(1.f));

    ImFont* f = font_medium(k_text_size);
    const float cy = trigger.GetCenter().y;
    draw_text(dl, f, ImVec2(trigger.Min.x + px(k_trigger_pad), ImFloor(cy - f->LegacySize * 0.5f)),
              c_foreground, label);

    const ImVec2 chevron(trigger.Max.x - px(k_trigger_pad) - px(k_chevron),
                         cy - px(k_chevron) * 0.5f);
    const int mark = vertex_mark(dl);
    icons::draw(icons::id::chevron_down, dl, chevron, px(k_chevron),
                open ? c_foreground : c_muted_foreground);
    rotate_vertices(dl, mark, IM_PI * flip, chevron + ImVec2(px(k_chevron), px(k_chevron)) * 0.5f);
}

void draw_row(ImDrawList* dl, int i, float open)
{
    const float p = motion::k_ease_out(
        ImSaturate((g_elapsed - k_delay - k_stagger * static_cast<float>(i)) / k_move));
    const float alpha = (g_exiting ? 1.f - p : p) * open;
    const float travel = g_exiting ? p : 1.f - p;
    ImRect row = row_rect(g_panel.panel, i);
    row.Translate(ImVec2(0.f, -px(k_rise) * travel));

    const bool selected = i == g_panel.value;
    const bool hovered = !g_exiting && i == g_panel.hovered;
    if (selected)
        dl->AddRectFilled(row.Min, row.Max, motion::with_alpha(c_primary, k_row_selected * alpha),
                          px(k_row_round));
    else if (hovered)
        dl->AddRectFilled(row.Min, row.Max,
                          motion::with_alpha(motion::mix(c_card, c_highlight, k_row_hover), alpha),
                          px(k_row_round));

    ImFont* f = selected ? font_semibold(k_row_text_size) : font_medium(k_row_text_size);
    const ImU32 ink = selected ? c_primary : hovered ? c_foreground : c_muted_foreground;
    draw_text_blur(
        dl, f,
        ImVec2(row.Min.x + px(k_row_text_x), ImFloor(row.GetCenter().y - f->LegacySize * 0.5f)),
        motion::with_alpha(ink, alpha), g_panel.items[i], px(k_blur) * travel);
}
}

void close_dropdown()
{
    set_open(0);
}

bool dropdown(const char* id, const ImVec2& top_right, std::span<const char* const> items,
              int* value)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    const ImGuiID item_id = window->GetID(id);
    const int count = ImMin(static_cast<int>(items.size()), k_max_items);
    items = items.first(static_cast<std::size_t>(count));
    const ImRect trigger = trigger_rect(top_right, items);
    const ImRect panel = panel_rect(trigger, count);

    const bool was_open = g_open == item_id;
    rows_result rows;
    if (was_open)
    {
        rows = update_rows(id, panel, count, value);
        if (ImGui::IsKeyPressed(ImGuiKey_Escape, false) ||
            clicked_outside(panel, trigger, g_opened_frame))
            set_open(0);
    }

    claim_item(id, trigger);
    bool hovered = false, held = false;
    if (ImGui::ButtonBehavior(trigger, item_id, &hovered, &held))
    {
        set_open(was_open ? 0 : item_id);
        g_opened_frame = ImGui::GetFrameCount();
    }

    const bool open = g_open == item_id;
    if (was_open || open)
    {
        g_panel.panel = panel;
        g_panel.count = count;
        for (int i = 0; i < count; i++)
            g_panel.items[i] = items[i];
        g_panel.value = *value;
        g_panel.hovered = rows.hovered;
    }

    draw_trigger(window->DrawList, *ui_runtime::animation_state<dropdown_state>(item_id), trigger,
                 items[ImClamp(*value, 0, count - 1)], open, hovered);
    return rows.changed;
}

void draw_dropdown_panel(ImDrawList* dl)
{
    if (g_panel.count == 0)
        return;
    g_elapsed += ImGui::GetIO().DeltaTime;
    const float total = k_delay + k_stagger * static_cast<float>(g_panel.count) + k_move;
    if (g_exiting && g_elapsed >= total)
    {
        g_panel.count = 0;
        return;
    }

    const float p = motion::k_ease_out(ImSaturate(g_elapsed / k_open));
    const float open = g_exiting ? 1.f - p : p;

    const int mark = vertex_mark(dl);
    popover_panel(dl, g_panel.panel, px(k_panel_round));
    fade_vertices(dl, mark, open);
    for (int i = 0; i < g_panel.count; i++)
        draw_row(dl, i, open);
    translate_vertices(dl, mark, ImVec2(0.f, -px(k_panel_rise) * (1.f - open)));
}
}
