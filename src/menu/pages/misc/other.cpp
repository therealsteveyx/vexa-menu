#include "menu/pages/misc/other.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/columns.h"
#include "menu/layout/section.h"

namespace vexa::menu
{
namespace
{
void crosshair(const ImRect& rect)
{
    features::other_settings& f = features::other;
    section s(rect, icons::id::crosshair, text::section_crosshair);

    s.toggle(text::draw_crosshair, &f.crosshair);
    s.begin_dim(!f.crosshair);
    const char* styles[] = {tr(text::cross), tr(text::dot), tr(text::circle)};
    s.segmented(text::style, styles, &f.crosshair_style);
    s.slider(text::size, &f.crosshair_size, 2.f, 20.f, "%.0f");
    s.end_dim();
    s.toggle(text::hitmarker, &f.hitmarker);
    s.toggle(text::hit_sound, &f.hit_sound);
}

void overlay(const ImRect& rect)
{
    features::other_settings& f = features::other;
    section s(rect, icons::id::monitor, text::section_overlay);

    s.toggle(text::watermark, &f.watermark);
    s.toggle(text::fps_counter, &f.fps_counter);
    const char* limits[] = {"60", "120", "240", "360", tr(text::unlimited)};
    s.dropdown(text::fps_limit, limits, &f.fps_limit);
    s.toggle(text::spectator_list, &f.spectator_list);
}
}

void misc_other_page(const ImRect& area)
{
    const auto [left, right] = split_columns(area);
    crosshair(left);
    overlay(right);
}
}
