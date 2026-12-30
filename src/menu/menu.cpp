#include "menu/menu.h"

#include "assets/logo.h"
#include "menu/data/features.h"
#include "menu/layout/breadcrumb.h"
#include "menu/layout/sidebar.h"
#include "menu/layout/tab_bar.h"
#include "menu/pages/aimbot/general.h"
#include "menu/pages/aimbot/targeting.h"
#include "menu/pages/config/configs.h"
#include "menu/pages/config/settings.h"
#include "menu/pages/misc/movement.h"
#include "menu/pages/misc/other.h"
#include "menu/pages/visuals/players.h"
#include "menu/pages/visuals/radar.h"
#include "menu/pages/visuals/world.h"
#include "menu/style.h"
#include "menu/widgets/bevel.h"
#include "menu/widgets/color_picker.h"
#include "menu/widgets/dropdown.h"
#include "menu/widgets/language_select.h"
#include "menu/widgets/popover.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/theme.h"

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
namespace
{
constexpr ImGuiWindowFlags k_window_flags =
    ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground |
    ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse |
    ImGuiWindowFlags_NoSavedSettings;

constexpr float k_toggle_duration = 0.15f;
constexpr float k_hidden_scale = 0.97f;
constexpr float k_brand_logo = 20.f;
constexpr float k_brand_pad = 16.f;
constexpr float k_brand_divider_inset = 6.f;
constexpr float k_seam_shade = 0.5f;
constexpr float k_sidebar_shade = 0.25f;

motion::presence g_presence;
bool g_visible = true;

void draw_brand(ImDrawList* dl, const ImRect& brand)
{
    const float logo_h = px(k_brand_logo);
    logo::draw(dl,
               ImVec2(brand.Min.x + px(k_brand_pad), ImFloor(brand.GetCenter().y - logo_h * 0.5f)),
               logo_h);
    dl->AddRectFilled(ImVec2(brand.Max.x - px(1.f), brand.Min.y + px(k_brand_divider_inset)),
                      ImVec2(brand.Max.x, brand.Max.y - px(k_brand_divider_inset)), c_border);
}

void draw_body(ImDrawList* dl, const ImRect& body, const ImRect& side)
{
    dl->AddRectFilled(body.Min, body.Max, c_background, px(style::k_rounding),
                      ImDrawFlags_RoundCornersBottom);
    dl->AddRectFilled(body.Min, ImVec2(body.Max.x, body.Min.y + px(1.f)),
                      motion::mix(c_background, c_shadow, k_seam_shade));
    dl->AddRectFilled(side.Min, side.Max, motion::mix(c_background, c_shadow, k_sidebar_shade),
                      px(style::k_rounding), ImDrawFlags_RoundCornersBottomLeft);
    dl->AddRectFilled(ImVec2(side.Max.x - px(1.f), side.Min.y), side.Max, c_border);
}

void draw_page(const ImRect& area, tab current, int page)
{
    using page_fn = void (*)(const ImRect&);
    static constexpr page_fn k_aimbot[] = {aimbot_general_page, aimbot_targeting_page};
    static constexpr page_fn k_visuals[] = {visuals_players_page, visuals_world_page,
                                            visuals_radar_page};
    static constexpr page_fn k_misc[] = {misc_movement_page, misc_other_page};
    static constexpr page_fn k_config[] = {config_configs_page, config_settings_page};

    switch (current)
    {
    case tab::aimbot:
        k_aimbot[page](area);
        break;
    case tab::visuals:
        k_visuals[page](area);
        break;
    case tab::misc:
        k_misc[page](area);
        break;
    case tab::config:
        k_config[page](area);
        break;
    }
}

void draw_outline(ImDrawList* dl, const ImRect& panel)
{
    const ImVec2 edge = px(0.5f, 0.5f);
    dl->AddRect(panel.Min + edge, panel.Max - edge, c_border, px(style::k_rounding), px(1.f));
}
}

void toggle_visible()
{
    g_visible = !g_visible;
    close_dropdown();
    close_language_select();
    close_color_picker();
}

void render(const ImVec2& origin)
{
    const float dt = ImGui::GetIO().DeltaTime;
    set_accent(features::menu.accent);

    g_presence.update(g_visible, dt, k_toggle_duration);
    if (!g_presence.mounted)
        return;
    const float shown = motion::k_ease_out(
        ImSaturate((g_presence.exiting ? g_presence.out : g_presence.in) / k_toggle_duration));
    const float alpha = g_presence.exiting ? 1.f - shown : shown;

    ImGui::SetNextWindowPos(origin);
    ImGui::SetNextWindowSize(px(style::k_width, style::k_height));

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.f, 0.f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.f);
    ImGui::Begin("##vexa_menu", nullptr, k_window_flags);
    ImGui::PopStyleVar(2);

    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImDrawList* dl = window->DrawList;
    const ImRect panel(window->Pos, window->Pos + window->Size);
    const ImRect bar(panel.Min, ImVec2(panel.Max.x, panel.Min.y + px(style::k_tab_bar_h)));
    raised(dl, bar, px(style::k_rounding), ImDrawFlags_RoundCornersTop);
    const ImRect brand(bar.Min, ImVec2(panel.Min.x + px(style::k_sidebar_w), bar.Max.y));
    draw_brand(dl, brand);
    const tab current = tab_bar(ImRect(ImVec2(brand.Max.x, bar.Min.y), bar.Max));
    language_select(ImVec2(bar.Max.x - px(style::k_language_inset), bar.GetCenter().y));

    const ImRect body(ImVec2(panel.Min.x, bar.Max.y), panel.Max);
    const ImRect side(ImVec2(body.Min.x, body.Min.y + px(1.f)),
                      ImVec2(body.Min.x + px(style::k_sidebar_w), body.Max.y));
    draw_body(dl, body, side);

    const int page = sidebar(side, current);

    const ImRect content(ImVec2(side.Max.x, side.Min.y) +
                             px(style::k_content_pad, style::k_content_pad),
                         body.Max - px(style::k_content_pad, style::k_content_pad));
    breadcrumb(dl, content.Min, px(style::k_breadcrumb_h), tr(tab_label(current)),
               tr(page_label(current, page)));

    const ImRect area(
        ImVec2(content.Min.x, content.Min.y + px(style::k_breadcrumb_h + style::k_breadcrumb_gap)),
        content.Max);
    draw_page(area, current, page);

    draw_popovers(dl);
    draw_outline(dl, panel);
    draw_dropdown_panel(dl);
    fade_vertices(dl, 0, alpha);
    scale_vertices(dl, 0, motion::lerp(k_hidden_scale, 1.f, alpha), panel.GetCenter());
    ImGui::End();
}
}
