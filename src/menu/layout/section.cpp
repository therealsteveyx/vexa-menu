#include "menu/layout/section.h"

#include "menu/data/strings.h"
#include "menu/style.h"
#include "menu/widgets/bevel.h"
#include "menu/widgets/button.h"
#include "menu/widgets/color_picker.h"
#include "menu/widgets/dropdown.h"
#include "menu/widgets/item.h"
#include "menu/widgets/keybind.h"
#include "menu/widgets/segmented.h"
#include "menu/widgets/slider.h"
#include "menu/widgets/toggle.h"
#include "ui/controls/scroll.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/runtime.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_section_header = 40.f;
constexpr float k_section_pad = 8.f;
constexpr float k_first_row_gap = 4.f;
constexpr float k_row = 34.f;
constexpr float k_segment_row = 58.f;
constexpr float k_slider_row = 50.f;
constexpr float k_button_row = 40.f;
constexpr float k_entry_row = 46.f;
constexpr float k_pad_x = 14.f;
constexpr float k_icon = 14.f;
constexpr float k_icon_gap = 8.f;
constexpr float k_title_size = 13.f;
constexpr float k_label_size = 13.f;
constexpr float k_value_size = 12.f;
constexpr float k_value_gap = 10.f;
constexpr float k_slider_label_y = 16.f;
constexpr float k_slider_track_y = 30.f;
constexpr float k_slider_hit = 16.f;
constexpr float k_segment_top = 28.f;
constexpr float k_dim = 0.4f;
constexpr float k_entry_round = 6.f;
constexpr float k_entry_pad = 10.f;
constexpr float k_entry_select = 0.05f;
constexpr float k_entry_hover = 0.03f;
constexpr float k_entry_title_y = 15.f;
constexpr float k_entry_subtitle_y = 31.f;
constexpr float k_badge_size = 11.f;
constexpr float k_badge_pad = 7.f;
constexpr float k_badge_h = 18.f;
constexpr float k_badge_alpha = 0.18f;
constexpr float k_body_pad = 6.f;
constexpr float k_edge_fade = 18.f;

struct scroll_state
{
    smooth_scroll scroll;
    float content = 0.f;
};

void fade_edges(ImDrawList* dl, int first_vertex, const ImRect& view, bool top, bool bottom)
{
    const float band = px(k_edge_fade);
    for (int i = first_vertex; i < dl->VtxBuffer.Size; i++)
    {
        ImDrawVert& v = dl->VtxBuffer[i];
        float keep = 1.f;
        if (top)
            keep = ImMin(keep, ImSaturate((v.pos.y - view.Min.y) / band));
        if (bottom)
            keep = ImMin(keep, ImSaturate((view.Max.y - v.pos.y) / band));
        if (keep < 1.f)
            v.col = motion::with_alpha(v.col, keep);
    }
}
}

section::section(const ImRect& rect, icons::id icon, text title)
    : dl_(ImGui::GetWindowDrawList()), left_(rect.Min.x + px(k_pad_x)),
      right_(rect.Max.x - px(k_pad_x)), y_(rect.Min.y + px(k_section_header + k_first_row_gap)),
      bottom_(rect.Max.y - px(k_section_pad))
{
    raised(dl_, rect, px(style::k_group_rounding));
    const float rule_y = rect.Min.y + px(k_section_header);
    dl_->AddRectFilled(ImVec2(rect.Min.x + px(1.f), rule_y),
                       ImVec2(rect.Max.x - px(1.f), rule_y + px(1.f)), c_border);

    const float cy = rect.Min.y + px(k_section_header) * 0.5f;
    icons::draw(icon, dl_, ImVec2(left_, cy - px(k_icon) * 0.5f), px(k_icon), c_primary);
    ImFont* f = font_semibold(k_title_size);
    draw_text(dl_, f, ImVec2(left_ + px(k_icon) + px(k_icon_gap), cy - f->LegacySize * 0.5f),
              c_foreground, tr(title));
    ImGui::PushID(text_id(title));
}

section::~section()
{
    ImGui::PopID();
}

ImRect section::body() const
{
    return ImRect(ImVec2(left_, y_ + px(k_first_row_gap)),
                  ImVec2(right_, bottom_ - px(k_body_pad)));
}

ImRect section::next_row(float height)
{
    const ImRect row(ImVec2(left_, y_), ImVec2(right_, y_ + px(height)));
    y_ += px(height);
    return row;
}

float section::draw_label(const char* text, float x, float center_y) const
{
    ImFont* f = font_medium(k_label_size);
    draw_text(dl_, f, ImVec2(x, ImFloor(center_y - f->LegacySize * 0.5f)), c_foreground, text);
    return x + text_width(f, text);
}

void section::draw_value(const char* format, float value, float x, float center_y, bool right) const
{
    char buffer[32];
    ImFormatString(buffer, IM_ARRAYSIZE(buffer), format, value);
    ImFont* f = font_medium(k_value_size);
    const float w = text_width(f, buffer);
    draw_text(dl_, f, ImVec2(right ? x - w : x, ImFloor(center_y - f->LegacySize * 0.5f)),
              c_muted_foreground, buffer);
}

void section::toggle(text label, bool* value)
{
    const ImRect row = next_row(k_row);
    const float cy = row.GetCenter().y;
    draw_label(tr(label), row.Min.x, cy);
    menu::toggle(text_id(label), ImVec2(row.Max.x - px(k_toggle_w), cy - px(k_toggle_h) * 0.5f),
                 value);
}

void section::segmented(text label, std::span<const char* const> items, int* value)
{
    const ImRect row = next_row(k_segment_row);
    draw_label(tr(label), row.Min.x, row.Min.y + px(k_slider_label_y));
    const float top = row.Min.y + px(k_segment_top);
    menu::segmented(text_id(label),
                    ImRect(ImVec2(row.Min.x, top), ImVec2(row.Max.x, top + px(k_segment_h))), items,
                    value);
}

void section::slider(text label, float* value, float min, float max, const char* format)
{
    const ImRect row = next_row(k_slider_row);
    const float label_y = row.Min.y + px(k_slider_label_y);
    draw_label(tr(label), row.Min.x, label_y);
    draw_value(format, *value, row.Max.x, label_y, true);
    const float track_y = row.Min.y + px(k_slider_track_y);
    menu::slider(text_id(label),
                 ImRect(ImVec2(row.Min.x, track_y), ImVec2(row.Max.x, track_y + px(k_slider_hit))),
                 value, min, max);
}

void section::toggle_slider(text label, bool* value, float* amount, float min, float max,
                            const char* format)
{
    const ImRect row = next_row(k_slider_row);
    const float label_y = row.Min.y + px(k_slider_label_y);
    const float label_end = draw_label(tr(label), row.Min.x, label_y);
    draw_value(format, *amount, label_end + px(k_value_gap), label_y, false);
    menu::toggle(text_id(label),
                 ImVec2(row.Max.x - px(k_toggle_w), label_y - px(k_toggle_h) * 0.5f), value);

    const float track_y = row.Min.y + px(k_slider_track_y);
    begin_dim(!*value);
    ImGui::PushID("amount");
    menu::slider(text_id(label),
                 ImRect(ImVec2(row.Min.x, track_y), ImVec2(row.Max.x, track_y + px(k_slider_hit))),
                 amount, min, max);
    ImGui::PopID();
    end_dim();
}

void section::dropdown(text label, std::span<const char* const> items, int* value)
{
    const ImRect row = next_row(k_row);
    const float cy = row.GetCenter().y;
    draw_label(tr(label), row.Min.x, cy);
    menu::dropdown(text_id(label), ImVec2(row.Max.x, cy - px(k_dropdown_h) * 0.5f), items, value);
}

void section::color(text label, ImU32* value)
{
    const ImRect row = next_row(k_row);
    const float cy = row.GetCenter().y;
    draw_label(tr(label), row.Min.x, cy);
    menu::color_picker(text_id(label), ImVec2(row.Max.x, cy - px(k_color_chip_h) * 0.5f), value);
}

void section::keybind(text label, ImGuiKey* key)
{
    const ImRect row = next_row(k_row);
    const float cy = row.GetCenter().y;
    draw_label(tr(label), row.Min.x, cy);
    menu::keybind(text_id(label), ImVec2(row.Max.x, cy - px(k_keybind_h) * 0.5f), key);
}

bool section::button(text label, icons::id icon, button_kind kind)
{
    const ImRect row = next_row(k_button_row);
    const float top = row.Min.y + (row.GetHeight() - px(k_button_h)) * 0.5f;
    return menu::button(text_id(label),
                        ImRect(ImVec2(row.Min.x, top), ImVec2(row.Max.x, top + px(k_button_h))),
                        tr(label), icon, kind);
}

bool section::entry(const char* title, const char* subtitle, bool selected, bool active)
{
    const ImRect row = next_row(k_entry_row);
    const ImRect hit(ImVec2(row.Min.x - px(k_entry_pad), row.Min.y),
                     ImVec2(row.Max.x + px(k_entry_pad), row.Max.y));
    const ImGuiID id = claim_item(title, hit);
    bool hovered = false, held = false;
    const bool pressed = ImGui::ButtonBehavior(hit, id, &hovered, &held);

    color_tween* fill = ui_runtime::animation_state<color_tween>(id);
    const ImU32 target = selected  ? motion::mix(c_card, c_highlight, k_entry_select)
                         : hovered ? motion::mix(c_card, c_highlight, k_entry_hover)
                                   : motion::with_alpha(c_card, 0.f);
    dl_->AddRectFilled(hit.Min, hit.Max,
                       fill->update(target, ImGui::GetIO().DeltaTime, motion::k_fade),
                       px(k_entry_round));

    const float x = row.Min.x;
    draw_label(title, x, row.Min.y + px(k_entry_title_y));
    ImFont* small = font_medium(k_value_size);
    draw_text(dl_, small,
              ImVec2(x, ImFloor(row.Min.y + px(k_entry_subtitle_y) - small->LegacySize * 0.5f)),
              c_muted_foreground, subtitle);

    if (active)
    {
        ImFont* badge = font_semibold(k_badge_size);
        const char* text = tr(text::active);
        const float w = text_width(badge, text) + px(k_badge_pad) * 2.f;
        const float cy = row.GetCenter().y;
        const ImRect pill(ImVec2(row.Max.x - w, cy - px(k_badge_h) * 0.5f),
                          ImVec2(row.Max.x, cy + px(k_badge_h) * 0.5f));
        dl_->AddRectFilled(pill.Min, pill.Max, motion::with_alpha(c_primary, k_badge_alpha),
                           pill.GetHeight() * 0.5f);
        draw_text(dl_, badge,
                  ImVec2(pill.Min.x + px(k_badge_pad), ImFloor(cy - badge->LegacySize * 0.5f)),
                  c_primary, text);
    }
    return pressed;
}

void section::begin_scroll()
{
    view_ = ImRect(ImVec2(left_ - px(k_pad_x), y_), ImVec2(right_ + px(k_pad_x), bottom_));
    scroll_state* s = ui_runtime::animation_state<scroll_state>(ImGui::GetID("scroll"));
    offset_ = scroll_area(s->scroll, view_, s->content);
    y_ -= offset_;
    ImGui::PushClipRect(view_.Min, view_.Max, true);
    scroll_mark_ = vertex_mark(dl_);
}

void section::end_scroll()
{
    scroll_state* s = ui_runtime::animation_state<scroll_state>(ImGui::GetID("scroll"));
    s->content = y_ + offset_ - view_.Min.y;
    ImGui::PopClipRect();
    fade_edges(dl_, scroll_mark_, view_, offset_ > 0.5f,
               offset_ + view_.GetHeight() < s->content - 0.5f);
    scroll_mark_ = -1;
}

void section::begin_dim(bool dim)
{
    bool already_dim = false;
    for (int i = 0; i < dim_depth_; i++)
        already_dim = already_dim || dim_marks_[i] >= 0;
    if (dim_depth_ < k_dim_depth)
        dim_marks_[dim_depth_] = dim && !already_dim ? vertex_mark(dl_) : -1;
    dim_depth_++;
    ImGui::BeginDisabled(dim);
}

void section::end_dim()
{
    ImGui::EndDisabled();
    dim_depth_--;
    if (dim_depth_ < k_dim_depth && dim_marks_[dim_depth_] >= 0)
        fade_vertices(dl_, dim_marks_[dim_depth_], k_dim);
}
}
