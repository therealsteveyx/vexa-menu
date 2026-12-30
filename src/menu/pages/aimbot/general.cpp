#include "menu/pages/aimbot/general.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/columns.h"
#include "menu/layout/section.h"
#include "menu/previews/bone_picker.h"

namespace vexa::menu
{
namespace
{
void settings(const ImRect& rect)
{
    features::aimbot_settings& f = features::aimbot;
    section s(rect, icons::id::crosshair, text::tab_aimbot);

    s.begin_scroll();
    s.toggle(text::enabled, &f.enabled);
    s.begin_dim(!f.enabled);
    s.keybind(text::aim_key, &f.key);
    const char* modes[] = {tr(text::hold), tr(text::toggle)};
    s.segmented(text::mode, modes, &f.mode);
    s.slider(text::fov, &f.fov, 1.f, 100.f, "%.0f°");
    s.slider(text::smoothing, &f.smoothing, 1.f, 50.f, "%.1f");
    s.toggle(text::draw_fov, &f.draw_fov);
    s.toggle(text::visible_only_aim, &f.visible_only);
    s.end_dim();
    s.end_scroll();
}

void preview(const ImRect& rect)
{
    section s(rect, icons::id::user, text::target_bone);
    bone_picker(ImGui::GetWindowDrawList(), s.body(), &features::aimbot.bones);
}
}

void aimbot_general_page(const ImRect& area)
{
    const auto [left, right] = split_columns(area);
    settings(left);
    preview(right);
}
}
