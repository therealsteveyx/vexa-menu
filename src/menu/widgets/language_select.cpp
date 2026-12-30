#include "menu/widgets/language_select.h"

#include "assets/flags.h"
#include "core/language.h"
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
constexpr float k_pad = 10.f;
constexpr float k_round = 6.f;
constexpr float k_lit = 0.04f;
constexpr float k_flag = 12.f;
constexpr float k_flag_round = 2.f;
constexpr float k_gap = 7.f;
constexpr float k_chevron = 12.f;
constexpr float k_code_size = 12.f;
constexpr float k_name_size = 13.f;
constexpr float k_panel_w = 188.f;
constexpr float k_panel_gap = 6.f;
constexpr float k_panel_pad = 5.f;
constexpr float k_panel_round = 8.f;
constexpr float k_row_h = 30.f;
constexpr float k_row_round = 6.f;
constexpr float k_row_hover = 0.06f;
constexpr float k_row_selected = 0.16f;
constexpr float k_name_gap = 2.f;
constexpr float k_code_alpha = 0.6f;
constexpr float k_hidden = 0.01f;

struct select_state
{
    bool open = false;
    int opened_frame = -1;
    motion::spring presence{.seeded = true};
    motion::spring chevron{.seeded = true};
    color_tween edge;
    color_tween fill;
};

struct rows_result
{
    bool changed = false;
    int hovered = -1;
};

select_state& state()
{
    static select_state s;
    return s;
}

ImRect trigger_rect(const ImVec2& right_center)
{
    const float code_w = text_width(font_semibold(k_code_size), i18n::info(i18n::current()).code);
    const float w =
        px(k_pad) * 2.f + flags::size(px(k_flag)).x + px(k_gap) * 2.f + code_w + px(k_chevron);
    const float h = px(k_language_h);
    return ImRect(ImVec2(right_center.x - w, right_center.y - h * 0.5f),
                  ImVec2(right_center.x, right_center.y + h * 0.5f));
}

ImRect panel_rect(const ImRect& trigger)
{
    const float top = trigger.Max.y + px(k_panel_gap);
    return ImRect(
        ImVec2(trigger.Max.x - px(k_panel_w), top),
        ImVec2(trigger.Max.x, top + px(k_panel_pad) * 2.f + px(k_row_h) * i18n::k_language_count));
}

ImRect row_rect(const ImRect& panel, int i)
{
    const float y = panel.Min.y + px(k_panel_pad) + px(k_row_h) * static_cast<float>(i);
    return ImRect(ImVec2(panel.Min.x + px(k_panel_pad), y),
                  ImVec2(panel.Max.x - px(k_panel_pad), y + px(k_row_h)));
}

rows_result update_rows(select_state& s, const ImRect& panel)
{
    rows_result result;
    ImGui::PushID("language_select");
    for (int i = 0; i < i18n::k_language_count; i++)
    {
        const ImRect row = row_rect(panel, i);
        ImGui::PushID(i);
        const ImGuiID id = claim_item("row", row);
        ImGui::PopID();
        bool hovered = false, held = false;
        if (ImGui::ButtonBehavior(row, id, &hovered, &held))
        {
            const auto picked = static_cast<i18n::language>(i);
            result.changed = i18n::current() != picked;
            i18n::current() = picked;
            s.open = false;
        }
        if (hovered)
            result.hovered = i;
    }
    ImGui::ButtonBehavior(panel, claim_item("panel", panel), nullptr, nullptr);
    ImGui::PopID();
    return result;
}

void draw_trigger(ImDrawList* dl, select_state& s, const ImRect& trigger, i18n::language shown,
                  bool hovered)
{
    const float dt = ImGui::GetIO().DeltaTime;
    const float flip = s.chevron.to(s.open ? 1.f : 0.f, motion::k_spring_flip, dt);
    const ImU32 edge =
        s.edge.update(s.open || hovered ? c_border_strong : c_border, dt, motion::k_fade);
    const ImU32 fill = s.fill.update(s.open ? motion::mix(c_card, c_highlight, k_lit)
                                            : motion::mix(c_card, c_shadow, k_well),
                                     dt, motion::k_fade);
    dl->AddRectFilled(trigger.Min, trigger.Max, fill, px(k_round));
    dl->AddRect(trigger.Min, trigger.Max, edge, px(k_round), px(1.f));

    const float cy = trigger.GetCenter().y;
    const ImVec2 flag = flags::size(px(k_flag));
    float x = trigger.Min.x + px(k_pad);
    flags::draw(dl, shown, ImVec2(x, ImFloor(cy - flag.y * 0.5f)), px(k_flag), 1.f,
                px(k_flag_round));
    x += flag.x + px(k_gap);

    ImFont* f = font_semibold(k_code_size);
    const char* code = i18n::info(shown).code;
    draw_text(dl, f, ImVec2(x, ImFloor(cy - f->LegacySize * 0.5f)), c_foreground, code);
    x += text_width(f, code) + px(k_gap);

    const ImVec2 chevron(x, cy - px(k_chevron) * 0.5f);
    const int mark = vertex_mark(dl);
    icons::draw(icons::id::chevron_down, dl, chevron, px(k_chevron),
                s.open ? c_foreground : c_muted_foreground);
    rotate_vertices(dl, mark, IM_PI * flip, chevron + ImVec2(px(k_chevron), px(k_chevron)) * 0.5f);
}

void draw_row(ImDrawList* dl, const ImRect& row, i18n::language which, bool hovered)
{
    const bool selected = which == i18n::current();
    if (selected)
        dl->AddRectFilled(row.Min, row.Max, motion::with_alpha(c_primary, k_row_selected),
                          px(k_row_round));
    else if (hovered)
        dl->AddRectFilled(row.Min, row.Max, motion::mix(c_card, c_highlight, k_row_hover),
                          px(k_row_round));

    const float cy = row.GetCenter().y;
    const ImVec2 flag = flags::size(px(k_flag));
    float x = row.Min.x + px(k_pad) - px(k_panel_pad);
    flags::draw(dl, which, ImVec2(x, ImFloor(cy - flag.y * 0.5f)), px(k_flag), 1.f,
                px(k_flag_round));
    x += flag.x + px(k_gap) + px(k_name_gap);

    ImFont* f = selected ? font_semibold(k_name_size) : font_medium(k_name_size);
    const ImU32 ink = selected ? c_primary : hovered ? c_foreground : c_muted_foreground;
    draw_text(dl, f, ImVec2(x, ImFloor(cy - f->LegacySize * 0.5f)), ink, i18n::info(which).name);

    ImFont* small = font_medium(k_code_size);
    const char* code = i18n::info(which).code;
    draw_text(dl, small,
              ImVec2(row.Max.x - px(k_pad) + px(k_panel_pad) - text_width(small, code),
                     ImFloor(cy - small->LegacySize * 0.5f)),
              motion::with_alpha(c_muted_foreground, k_code_alpha), code);
}
}

void close_language_select()
{
    state().open = false;
}

bool language_select(const ImVec2& right_center)
{
    select_state& s = state();
    const i18n::language shown = i18n::current();
    const ImRect trigger = trigger_rect(right_center);
    const ImRect panel = panel_rect(trigger);

    rows_result rows;
    if (s.open)
    {
        rows = update_rows(s, panel);
        if (ImGui::IsKeyPressed(ImGuiKey_Escape, false) ||
            clicked_outside(panel, trigger, s.opened_frame))
            s.open = false;
    }

    const ImGuiID trigger_id = claim_item("language_trigger", trigger);
    bool hovered = false, held = false;
    if (ImGui::ButtonBehavior(trigger, trigger_id, &hovered, &held))
    {
        s.open = !s.open;
        s.opened_frame = ImGui::GetFrameCount();
    }
    draw_trigger(ImGui::GetWindowDrawList(), s, trigger, shown, hovered);

    const float t = ImSaturate(
        s.presence.to(s.open ? 1.f : 0.f, motion::k_spring_swap, ImGui::GetIO().DeltaTime));
    if (t <= k_hidden)
        return rows.changed;

    ImDrawList* layer = begin_popover();
    popover_panel(layer, panel, px(k_panel_round));
    for (int i = 0; i < i18n::k_language_count; i++)
        draw_row(layer, row_rect(panel, i), static_cast<i18n::language>(i), i == rows.hovered);
    end_popover(t);
    return rows.changed;
}
}
