#include "menu/previews/esp_preview.h"

#include "menu/data/strings.h"
#include "menu/previews/figure.h"
#include "menu/widgets/bevel.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_corner = 18.f;
constexpr float k_bar = 3.f;
constexpr float k_bar_gap = 5.f;
constexpr float k_health = 0.72f;
constexpr ImU32 k_health_ramp[] = {
    IM_COL32(0xE5, 0x48, 0x4D, 0xFF), IM_COL32(0xF0, 0x88, 0x3E, 0xFF),
    IM_COL32(0xF2, 0xC9, 0x4C, 0xFF), IM_COL32(0x5C, 0xC9, 0x7A, 0xFF)};
constexpr float k_label_gap = 6.f;
constexpr float k_name_size = 12.f;
constexpr float k_distance_size = 11.f;
constexpr float k_bone = 1.f;
constexpr float k_bounding_fill = 0.08f;
constexpr float k_sample_distance = 124.f;
constexpr float k_head_circle = 20.f;
constexpr float k_snapline = 1.f;
constexpr float k_snapline_alpha = 0.7f;
constexpr float k_snapline_gap = 4.f;
constexpr float k_line_gap = 2.f;

constexpr ImVec2 k_box_min{90.f, 56.f};
constexpr ImVec2 k_box_max{210.f, 318.f};

struct preview_state
{
    motion::spring overlay;
    motion::spring box;
    motion::spring bounding;
    motion::spring name;
    motion::spring skeleton;
    motion::spring health;
    motion::spring distance;
    motion::spring weapon;
    motion::spring head;
    motion::spring snapline;
    int box_style = 2;
};

preview_state& state()
{
    static preview_state s;
    return s;
}

void draw_box(ImDrawList* dl, const ImRect& box, int style, float thickness, ImU32 col)
{
    if (style == 1)
    {
        dl->AddRect(box.Min, box.Max, col, 0.f, thickness);
        return;
    }
    const float c = ImMin(px(k_corner), box.GetWidth() * 0.3f);
    const ImVec2 corners[] = {box.Min, ImVec2(box.Max.x, box.Min.y), ImVec2(box.Min.x, box.Max.y),
                              box.Max};
    const ImVec2 dirs[] = {{1.f, 1.f}, {-1.f, 1.f}, {1.f, -1.f}, {-1.f, -1.f}};
    for (int i = 0; i < 4; i++)
    {
        const ImVec2 p = corners[i];
        const ImVec2 points[] = {ImVec2(p.x + dirs[i].x * c, p.y), p,
                                 ImVec2(p.x, p.y + dirs[i].y * c)};
        dl->AddPolyline(points, 3, col, thickness);
    }
}

void draw_health(ImDrawList* dl, const ImRect& box, int position, ImU32 track, float alpha)
{
    const float bar = px(k_bar);
    const float gap = px(k_bar_gap);
    const bool vertical = position == 0 || position == 2;
    ImRect rect;
    if (vertical)
    {
        const float x = position == 0 ? box.Min.x - gap - bar : box.Max.x + gap;
        rect = ImRect(ImVec2(x, box.Min.y), ImVec2(x + bar, box.Max.y));
    }
    else
    {
        const float y = position == 1 ? box.Min.y - gap - bar : box.Max.y + gap;
        rect = ImRect(ImVec2(box.Min.x, y), ImVec2(box.Max.x, y + bar));
    }
    dl->AddRectFilled(rect.Min, rect.Max, track);

    const int steps = IM_ARRAYSIZE(k_health_ramp) - 1;
    for (int i = 0; i < steps; i++)
    {
        const float t0 = k_health * static_cast<float>(i) / static_cast<float>(steps);
        const float t1 = k_health * static_cast<float>(i + 1) / static_cast<float>(steps);
        const ImU32 from = motion::with_alpha(k_health_ramp[i], alpha);
        const ImU32 to = motion::with_alpha(k_health_ramp[i + 1], alpha);
        if (vertical)
        {
            const float y0 = rect.Max.y - rect.GetHeight() * t0;
            const float y1 = rect.Max.y - rect.GetHeight() * t1;
            dl->AddRectFilledMultiColor(ImVec2(rect.Min.x, y1), ImVec2(rect.Max.x, y0), to, to,
                                        from, from);
        }
        else
        {
            const float x0 = rect.Min.x + rect.GetWidth() * t0;
            const float x1 = rect.Min.x + rect.GetWidth() * t1;
            dl->AddRectFilledMultiColor(ImVec2(x0, rect.Min.y), ImVec2(x1, rect.Max.y), from, to,
                                        to, from);
        }
    }
}

void draw_centered(ImDrawList* dl, ImFont* f, float cx, float y, ImU32 col, const char* text)
{
    const float w = text_width(f, text);
    draw_text(dl, f, ImVec2(ImFloor(cx - w * 0.5f), ImFloor(y)), col, text);
}
}

void esp_preview(ImDrawList* dl, const ImRect& rect, const features::players_esp& esp)
{
    preview_state& s = state();
    const float dt = ImGui::GetIO().DeltaTime;
    inset(dl, rect);
    if (esp.box_style != 0)
        s.box_style = esp.box_style;

    const figure::view v = figure::fit(rect);
    figure::draw(dl, v);

    const float overlay = motion::fade(s.overlay, esp.enabled, dt);
    const float box_a = overlay * motion::fade(s.box, esp.box_style != 0, dt);
    const float bounding_a = box_a * motion::fade(s.bounding, esp.box_type == 1, dt);
    const float name_a = overlay * motion::fade(s.name, esp.draw_name, dt);
    const float skeleton_a = overlay * motion::fade(s.skeleton, esp.draw_skeleton, dt);
    const float health_a = overlay * motion::fade(s.health, esp.health_bar, dt);
    const float distance_a = overlay * motion::fade(s.distance, esp.draw_distance, dt);
    const float weapon_a = overlay * motion::fade(s.weapon, esp.draw_weapon, dt);
    const float head_a = overlay * motion::fade(s.head, esp.draw_head, dt);
    const float snapline_a = overlay * motion::fade(s.snapline, esp.snaplines, dt);

    const ImRect box(v.at(k_box_min), v.at(k_box_max));
    if (skeleton_a > 0.f)
        for (const auto& bone : figure::k_bones)
            dl->AddLine(v.at(bone[0]), v.at(bone[1]),
                        motion::with_alpha(esp.skeleton_color, skeleton_a), px(k_bone));
    if (head_a > 0.f)
        dl->AddCircle(v.at(figure::k_head), k_head_circle * v.scale,
                      motion::with_alpha(esp.skeleton_color, head_a), 0, px(k_bone));
    if (bounding_a > 0.f)
        dl->AddRectFilled(box.Min, box.Max,
                          motion::with_alpha(esp.box_color, k_bounding_fill * bounding_a));
    if (box_a > 0.f)
        draw_box(dl, box, s.box_style, px(esp.box_thickness),
                 motion::with_alpha(esp.box_color, box_a));
    if (health_a > 0.f)
        draw_health(dl, box, esp.health_bar_position,
                    motion::with_alpha(motion::mix(c_card, c_highlight, 0.08f), health_a),
                    health_a);

    const float bar_space = px(k_bar) + px(k_bar_gap);
    const bool bar_above = esp.health_bar && esp.health_bar_position == 1;
    const bool bar_below = esp.health_bar && esp.health_bar_position == 3;

    float above = box.Min.y - (bar_above ? bar_space : 0.f);
    if (name_a > 0.f)
    {
        ImFont* name = font_semibold(k_name_size);
        const float name_y = above - px(k_label_gap) - name->LegacySize;
        draw_centered(dl, name, box.GetCenter().x, name_y, motion::with_alpha(c_foreground, name_a),
                      tr(text::sample_player));
        above -= (px(k_label_gap) + name->LegacySize) * name_a;
    }

    ImFont* small = font_medium(k_distance_size);
    float below = box.Max.y + px(k_label_gap) + (bar_below ? bar_space : 0.f);
    if (distance_a > 0.f)
    {
        char distance[16];
        ImFormatString(distance, IM_ARRAYSIZE(distance), "%.0fm", k_sample_distance);
        draw_centered(dl, small, box.GetCenter().x, below,
                      motion::with_alpha(c_muted_foreground, distance_a), distance);
        below += (small->LegacySize + px(k_line_gap)) * distance_a;
    }
    if (weapon_a > 0.f)
    {
        draw_centered(dl, small, box.GetCenter().x, below,
                      motion::with_alpha(c_muted_foreground, weapon_a), tr(text::sample_weapon));
        below += small->LegacySize * weapon_a;
    }
    if (distance_a <= 0.f && weapon_a <= 0.f)
        below = box.Max.y + (bar_below ? bar_space : 0.f);

    if (snapline_a > 0.f)
    {
        const bool from_top = esp.snapline_origin == 0;
        const ImVec2 from(rect.GetCenter().x, from_top ? rect.Min.y : rect.Max.y);
        const ImVec2 to(box.GetCenter().x,
                        from_top ? above - px(k_snapline_gap) : below + px(k_snapline_gap));
        dl->AddLine(from, to, motion::with_alpha(esp.box_color, k_snapline_alpha * snapline_a),
                    px(k_snapline));
    }
}
}
