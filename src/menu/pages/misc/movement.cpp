#include "menu/pages/misc/movement.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/columns.h"
#include "menu/layout/section.h"

namespace vexa::menu
{
namespace
{
void movement(const ImRect& rect)
{
    features::movement_settings& f = features::movement;
    section s(rect, icons::id::move, text::page_movement);

    s.toggle(text::bunny_hop, &f.bunny_hop);
    s.toggle(text::auto_strafe, &f.auto_strafe);
    s.toggle(text::fast_stop, &f.fast_stop);
    s.toggle(text::infinite_stamina, &f.infinite_stamina);
}

void camera(const ImRect& rect)
{
    features::movement_settings& f = features::movement;
    section s(rect, icons::id::camera, text::section_camera);

    s.toggle_slider(text::fov_changer, &f.fov_changer, &f.fov, 60.f, 120.f, "%.0f°");
    s.toggle_slider(text::third_person, &f.third_person, &f.third_person_distance, 1.f, 8.f,
                    "%.1fm");
    s.toggle(text::no_camera_shake, &f.no_camera_shake);
}
}

void misc_movement_page(const ImRect& area)
{
    const auto [left, right] = split_columns(area);
    movement(left);
    camera(right);
}
}
