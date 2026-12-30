#include "menu/pages/visuals/players.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/columns.h"
#include "menu/layout/section.h"
#include "menu/previews/esp_preview.h"

namespace vexa::menu
{
namespace
{
void drawing(const ImRect& rect)
{
    features::players_esp& f = features::players;
    section s(rect, icons::id::pen_tool, text::section_drawing);

    s.begin_scroll();
    s.toggle(text::enabled, &f.enabled);
    s.begin_dim(!f.enabled);

    const char* box_types[] = {tr(text::box), tr(text::bounding_box)};
    s.segmented(text::box_type, box_types, &f.box_type);
    const char* box_styles[] = {tr(text::none), tr(text::simple), tr(text::cornered)};
    s.segmented(text::box_style, box_styles, &f.box_style);

    s.slider(text::box_thickness, &f.box_thickness, 1.f, 5.f, "%.1f");
    s.slider(text::max_draw_distance, &f.max_distance, 50.f, 1000.f, "%.0fm");
    s.toggle_slider(text::draw_name, &f.draw_name, &f.name_distance, 50.f, 500.f, "< %.0fm");
    s.toggle(text::draw_distance, &f.draw_distance);
    s.toggle(text::draw_weapon, &f.draw_weapon);
    s.toggle(text::draw_skeleton, &f.draw_skeleton);
    s.toggle(text::draw_head, &f.draw_head);

    s.toggle(text::draw_health_bar, &f.health_bar);
    s.begin_dim(!f.health_bar);
    const char* positions[] = {tr(text::left), tr(text::top), tr(text::right), tr(text::bottom)};
    s.segmented(text::health_bar_position, positions, &f.health_bar_position);
    s.end_dim();

    s.toggle(text::draw_snaplines, &f.snaplines);
    s.begin_dim(!f.snaplines);
    const char* origins[] = {tr(text::top), tr(text::bottom)};
    s.segmented(text::snapline_origin, origins, &f.snapline_origin);
    s.end_dim();

    s.toggle(text::visible_check, &f.visible_check);
    s.toggle(text::offscreen_arrows, &f.offscreen_arrows);

    s.end_dim();
    s.end_scroll();
}

void preview(const ImRect& rect)
{
    section s(rect, icons::id::eye, text::section_preview);
    esp_preview(ImGui::GetWindowDrawList(), s.body(), features::players);
}
}

void visuals_players_page(const ImRect& area)
{
    const auto [left, right] = split_columns(area);
    drawing(left);
    preview(right);
}
}
