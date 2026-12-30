#include "menu/pages/config/configs.h"

#include "menu/data/features.h"
#include "menu/data/strings.h"
#include "menu/layout/columns.h"
#include "menu/layout/section.h"

#include <string>
#include <vector>

namespace vexa::menu
{
namespace
{
struct config_entry
{
    std::string name;
    int days;
};

std::vector<config_entry> g_configs = {{"Legit", 3}, {"Semi Rage", 1}, {"Rage", 6}};
int g_selected = 0;
int g_active = 0;
int g_created = 0;

void list(const ImRect& rect)
{
    section s(rect, icons::id::folder, text::page_configs);

    s.begin_scroll();
    for (int i = 0; i < static_cast<int>(g_configs.size()); i++)
    {
        char subtitle[64];
        if (g_configs[i].days == 0)
            ImFormatString(subtitle, IM_ARRAYSIZE(subtitle), "%s", tr(text::updated_now));
        else if (g_configs[i].days == 1)
            ImFormatString(subtitle, IM_ARRAYSIZE(subtitle), "%s", tr(text::updated_yesterday));
        else
            ImFormatString(subtitle, IM_ARRAYSIZE(subtitle), tr(text::updated_days),
                           g_configs[i].days);
        if (s.entry(g_configs[i].name.c_str(), subtitle, i == g_selected, i == g_active))
            g_selected = i;
    }
    s.end_scroll();
}

void actions(const ImRect& rect)
{
    section s(rect, icons::id::save, text::section_actions);

    const bool has_selection = g_selected >= 0 && g_selected < static_cast<int>(g_configs.size());
    s.begin_dim(!has_selection);
    if (s.button(text::load, icons::id::download, button_kind::primary) && has_selection)
        g_active = g_selected;
    s.end_dim();

    if (s.button(text::new_config, icons::id::plus, button_kind::secondary))
    {
        g_configs.push_back({"Config " + std::to_string(++g_created), 0});
        g_selected = static_cast<int>(g_configs.size()) - 1;
    }

    s.begin_dim(!has_selection || g_configs.size() <= 1);
    if (s.button(text::remove, icons::id::trash, button_kind::destructive) && has_selection &&
        g_configs.size() > 1)
    {
        g_configs.erase(g_configs.begin() + g_selected);
        if (g_active == g_selected)
            g_active = 0;
        else if (g_active > g_selected)
            g_active--;
        g_selected = ImMin(g_selected, static_cast<int>(g_configs.size()) - 1);
    }
    s.end_dim();
}
}

void config_configs_page(const ImRect& area)
{
    const auto [left, right] = split_columns(area);
    list(left);
    actions(right);
}
}
