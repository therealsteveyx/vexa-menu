#include "menu/pages/visuals/radar.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/columns.h"
#include "menu/layout/section.h"
#include "menu/previews/radar_preview.h"

namespace vexa::menu
{
namespace
{
void settings(const ImRect& rect)
{
    features::radar_settings& f = features::radar;
    section s(rect, icons::id::radar, text::section_radar);

    s.begin_scroll();
    s.toggle(text::enabled, &f.enabled);
    s.begin_dim(!f.enabled);
    const char* styles[] = {tr(text::circle), tr(text::square)};
    s.segmented(text::style, styles, &f.style);
    s.slider(text::size, &f.size, 120.f, 300.f, "%.0f");
    s.slider(text::zoom, &f.zoom, 0.5f, 3.f, "%.1fx");
    s.toggle(text::rotate_with_view, &f.rotate_with_view);
    s.toggle(text::show_teammates, &f.teammates);
    s.toggle(text::show_names, &f.names);
    s.slider(text::background_opacity, &f.background_opacity, 0.f, 100.f, "%.0f%%");
    s.end_dim();
    s.end_scroll();
}

void preview(const ImRect& rect)
{
    section s(rect, icons::id::eye, text::section_preview);
    radar_preview(ImGui::GetWindowDrawList(), s.body(), features::radar,
                  features::players.box_color);
}
}

void visuals_radar_page(const ImRect& area)
{
    const auto [left, right] = split_columns(area);
    settings(left);
    preview(right);
}
}
