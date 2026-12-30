#include "menu/previews/radar_preview.h"

#include "menu/data/strings.h"
#include "menu/widgets/bevel.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_range = 50.f;
constexpr float k_pad = 16.f;
constexpr float k_max_size = 300.f;
constexpr float k_square_round = 6.f;
constexpr float k_background = 0.05f;
constexpr float k_ring = 0.5f;
constexpr int k_ticks = 24;
constexpr float k_tick = 4.f;
constexpr float k_tick_major = 7.f;
constexpr float k_cone_fov = 1.5f;
constexpr float k_cone_alpha = 0.09f;
constexpr int k_cone_segments = 24;
constexpr float k_heading = 0.6f;
constexpr float k_arrow = 6.5f;
constexpr float k_self = 7.f;
constexpr float k_label_size = 11.f;
constexpr float k_ring_label_size = 10.f;
constexpr float k_label_gap = 7.f;
constexpr float k_north_inset = 14.f;
constexpr ImU32 k_teammate = IM_COL32(0x3F, 0x6F, 0xE0, 0xFF);

struct blip
{
    ImVec2 at;
    float facing;
    bool teammate;
};

constexpr blip k_blips[] = {
    {{12.f, -25.f}, 2.6f, false}, {{-30.f, -8.f}, 1.2f, false}, {{22.f, 18.f}, -2.2f, false},
    {{-8.f, 10.f}, 0.3f, true},   {{5.f, -14.f}, -0.4f, true},
};

struct radar_state
{
    motion::spring overlay;
    motion::spring circle;
    motion::spring size;
    motion::spring zoom;
    motion::spring rotating;
    motion::spring teammates;
    motion::spring names;
};

radar_state& state()
{
    static radar_state s;
    return s;
}

float follow(motion::spring& s, float target, float dt)
{
    return s.to(target, motion::k_spring_layout, dt);
}

ImVec2 rotate(const ImVec2& p, float angle)
{
    const float c = ImCos(angle);
    const float s = ImSin(angle);
    return ImVec2(p.x * c - p.y * s, p.x * s + p.y * c);
}

ImVec2 direction(float angle)
{
    return ImVec2(ImSin(angle), -ImCos(angle));
}

void draw_shape(ImDrawList* dl, const ImVec2& center, float r, float circle_a, ImU32 fill,
                ImU32 edge, float round)
{
    const ImVec2 half(r, r);
    if (circle_a < 1.f)
    {
        const float a = 1.f - circle_a;
        dl->AddRectFilled(center - half, center + half, motion::with_alpha(fill, a), round);
        dl->AddRect(center - half, center + half, motion::with_alpha(edge, a), round, px(1.f));
    }
    if (circle_a > 0.f)
    {
        dl->AddCircleFilled(center, r, motion::with_alpha(fill, circle_a));
        dl->AddCircle(center, r, motion::with_alpha(edge, circle_a), 0, px(1.f));
    }
}

void draw_cone(ImDrawList* dl, const ImVec2& center, float r, float angle, float alpha)
{
    const ImVec2 uv = dl->_Data->TexUvWhitePixel;
    const ImU32 inner = motion::with_alpha(c_highlight, k_cone_alpha * alpha);
    const ImU32 outer = motion::with_alpha(c_highlight, 0.f);
    dl->PrimReserve(k_cone_segments * 3, k_cone_segments + 2);
    const auto base = static_cast<ImDrawIdx>(dl->_VtxCurrentIdx);
    dl->PrimWriteVtx(center, uv, inner);
    for (int i = 0; i <= k_cone_segments; i++)
    {
        const float t = static_cast<float>(i) / k_cone_segments;
        const float a = angle - k_cone_fov * 0.5f + k_cone_fov * t;
        dl->PrimWriteVtx(center + direction(a) * r, uv, outer);
    }
    for (int i = 0; i < k_cone_segments; i++)
    {
        dl->PrimWriteIdx(base);
        dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 1 + i));
        dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 2 + i));
    }
}

void draw_ticks(ImDrawList* dl, const ImVec2& center, float r, float angle, ImU32 col)
{
    for (int i = 0; i < k_ticks; i++)
    {
        const ImVec2 d = direction(angle + IM_PI * 2.f * static_cast<float>(i) / k_ticks);
        const float len = px(i % (k_ticks / 4) == 0 ? k_tick_major : k_tick);
        dl->AddLine(center + d * (r - len), center + d * r, col, px(1.f));
    }
}

void draw_arrow(ImDrawList* dl, const ImVec2& at, float angle, float size, ImU32 col)
{
    const ImVec2 tip = at + direction(angle) * size;
    const ImVec2 left = at + direction(angle + 2.4f) * (size * 0.9f);
    const ImVec2 right = at + direction(angle - 2.4f) * (size * 0.9f);
    const ImVec2 notch = at + direction(angle + IM_PI) * (size * 0.3f);
    dl->AddTriangleFilled(tip, right, notch, col);
    dl->AddTriangleFilled(tip, notch, left, col);
}

void draw_ring_label(ImDrawList* dl, ImFont* f, const ImVec2& center, float ring_r, float meters,
                     ImU32 col)
{
    char label[16];
    ImFormatString(label, IM_ARRAYSIZE(label), "%.0fm", meters);
    const ImVec2 size = f->CalcTextSizeA(f->LegacySize, FLT_MAX, 0.f, label);
    const ImVec2 at = center + ImVec2(ring_r * 0.7071f, ring_r * 0.7071f);
    draw_text(dl, f, ImFloor(ImVec2(at.x - size.x - px(2.f), at.y - size.y - px(2.f))), col, label);
}
}

void radar_preview(ImDrawList* dl, const ImRect& rect, const features::radar_settings& radar,
                   ImU32 enemy)
{
    radar_state& s = state();
    const float dt = ImGui::GetIO().DeltaTime;
    inset(dl, rect);

    const float overlay = motion::fade(s.overlay, radar.enabled, dt);
    const float circle_a = motion::fade(s.circle, radar.style == 0, dt);
    const float size = follow(s.size, radar.size, dt);
    const float zoom = ImMax(follow(s.zoom, radar.zoom, dt), 0.01f);
    const float rotating = motion::fade(s.rotating, radar.rotate_with_view, dt);
    const float teammates_a = overlay * motion::fade(s.teammates, radar.teammates, dt);
    const float names_a = overlay * motion::fade(s.names, radar.names, dt);
    if (overlay <= 0.f)
        return;

    const ImVec2 center = rect.GetCenter();
    const float max_r = ImMin(rect.GetWidth(), rect.GetHeight()) * 0.5f - px(k_pad);
    const float r = max_r * ImSaturate(size / k_max_size);
    const float opacity = radar.background_opacity / 100.f;
    const float world_angle = -k_heading * rotating;
    const float view_angle = k_heading * (1.f - rotating);

    draw_shape(
        dl, center, r, circle_a,
        motion::with_alpha(motion::mix(c_card, c_highlight, k_background), overlay * opacity),
        motion::with_alpha(c_border_strong, overlay), px(k_square_round));
    draw_cone(dl, center, r, view_angle, overlay);
    dl->AddCircle(center, r * k_ring, motion::with_alpha(c_border, overlay), 0, px(1.f));
    draw_ticks(dl, center, r, world_angle, motion::with_alpha(c_border_strong, overlay));

    ImFont* ring_font = font_medium(k_ring_label_size);
    const ImU32 ring_col = motion::with_alpha(c_muted_foreground, overlay * 0.7f);
    const float range = k_range / zoom;
    draw_ring_label(dl, ring_font, center, r * k_ring, range * k_ring, ring_col);
    draw_ring_label(dl, ring_font, center, r, range, ring_col);

    ImFont* north = font_semibold(k_label_size);
    const ImVec2 north_at = center + direction(world_angle) * (r - px(k_north_inset));
    const ImVec2 north_size = north->CalcTextSizeA(north->LegacySize, FLT_MAX, 0.f, "N");
    draw_text(dl, north, ImFloor(north_at - north_size * 0.5f),
              motion::with_alpha(c_muted_foreground, overlay), "N");

    const float scale = r / range;
    const float limit = r - px(k_arrow) - px(1.f);
    ImFont* label = font_medium(k_label_size);
    for (const blip& b : k_blips)
    {
        const ImVec2 p = rotate(b.at, world_angle) * scale;
        const bool in_circle = p.x * p.x + p.y * p.y <= limit * limit;
        const bool in_square = ImFabs(p.x) <= limit && ImFabs(p.y) <= limit;
        if (!(circle_a >= 0.5f ? in_circle : in_square))
            continue;
        const float a = b.teammate ? teammates_a : overlay;
        if (a <= 0.f)
            continue;
        const ImVec2 at = center + p;
        draw_arrow(dl, at, b.facing + world_angle, px(k_arrow),
                   motion::with_alpha(b.teammate ? k_teammate : enemy, a));
        if (names_a > 0.f)
            draw_text(dl, label,
                      ImVec2(at.x + px(k_label_gap), ImFloor(at.y - label->LegacySize * 0.5f)),
                      motion::with_alpha(c_muted_foreground, a * names_a), tr(text::sample_player));
    }
    draw_arrow(dl, center, view_angle, px(k_self), motion::with_alpha(c_foreground, overlay));
}
}
