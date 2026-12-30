#include "menu/pages/visuals/world.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/columns.h"
#include "menu/layout/section.h"

namespace vexa::menu
{
namespace
{
void items(const ImRect& rect)
{
    features::world_esp& f = features::world;
    section s(rect, icons::id::package, text::section_items);

    s.begin_scroll();
    s.toggle(text::draw_items, &f.items);
    s.begin_dim(!f.items);
    s.toggle(text::item_names, &f.item_names);
    s.toggle(text::draw_distance, &f.item_distance);
    s.slider(text::max_draw_distance, &f.max_distance, 10.f, 500.f, "%.0fm");
    const char* rarities[] = {tr(text::all), tr(text::rare), tr(text::epic)};
    s.segmented(text::minimum_rarity, rarities, &f.minimum_rarity);
    s.toggle(text::group_items, &f.group_items);
    s.end_dim();
    s.end_scroll();
}

void vehicles(const ImRect& rect)
{
    features::world_esp& f = features::world;
    section s(rect, icons::id::car, text::section_vehicles);

    s.toggle(text::draw_vehicles, &f.vehicles);
    s.begin_dim(!f.vehicles);
    s.toggle(text::vehicle_health, &f.vehicle_health);
    s.slider(text::max_draw_distance, &f.vehicle_distance, 50.f, 1000.f, "%.0fm");
    s.end_dim();
}
}

void visuals_world_page(const ImRect& area)
{
    const auto [left, right] = split_columns(area);
    items(left);
    vehicles(right);
}
}
