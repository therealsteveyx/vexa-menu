#include "menu/pages/aimbot/targeting.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/columns.h"
#include "menu/layout/section.h"

namespace vexa::menu
{
namespace
{
void targeting(const ImRect& rect)
{
    features::aimbot_settings& f = features::aimbot;
    section s(rect, icons::id::user, text::page_targeting);

    s.begin_scroll();
    const char* priorities[] = {tr(text::distance), tr(text::fov), tr(text::health)};
    s.segmented(text::priority, priorities, &f.priority);
    s.slider(text::max_distance, &f.max_distance, 10.f, 1000.f, "%.0fm");
    s.toggle(text::ignore_teammates, &f.ignore_teammates);
    s.toggle(text::ignore_downed, &f.ignore_downed);
    s.slider(text::switch_delay, &f.switch_delay, 0.f, 1000.f, "%.0fms");
    s.end_scroll();
}

void behavior(const ImRect& rect)
{
    features::aimbot_settings& f = features::aimbot;
    section s(rect, icons::id::activity, text::section_behavior);

    s.toggle(text::prediction, &f.prediction);
    s.toggle_slider(text::recoil_control, &f.recoil_control, &f.recoil_strength, 0.f, 100.f,
                    "%.0f%%");
    s.toggle_slider(text::humanize, &f.humanize, &f.humanize_amount, 0.f, 100.f, "%.0f%%");
}
}

void aimbot_targeting_page(const ImRect& area)
{
    const auto [left, right] = split_columns(area);
    targeting(left);
    behavior(right);
}
}
