#include "menu/pages/config/settings.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/section.h"
#include "ui/runtime.h"

namespace vexa::menu
{
namespace
{
constexpr float k_scale_step = 5.f;

void menu_options(const ImRect& rect)
{
    features::menu_settings& f = features::menu;
    section s(rect, icons::id::settings, text::section_menu);

    s.color(text::accent_color, &f.accent);
    s.keybind(text::menu_key, &f.menu_key);
    s.keybind(text::unload_key, &f.unload_key);

    s.slider(text::menu_scale, &f.scale, 75.f, 150.f, "%.0f%%");
    if (ImGui::IsItemDeactivated())
    {
        f.scale = ImRound64(f.scale / k_scale_step) * k_scale_step;
        ui_runtime::set_user_scale(f.scale / 100.f);
    }
}
}

void config_settings_page(const ImRect& area)
{
    menu_options(area);
}
}
