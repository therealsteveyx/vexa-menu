#include "menu/layout/tab_bar.h"

#include "menu/data/strings.h"
#include "menu/widgets/item.h"
#include "ui/icons.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_inset = 6.f;
constexpr float k_pad_x = 14.f;
constexpr float k_icon = 16.f;
constexpr float k_icon_gap = 8.f;
constexpr float k_underline = 2.f;
constexpr float k_glow_h = 20.f;
constexpr float k_glow_alpha = 0.22f;

struct entry
{
    text label;
    icons::id icon;
};

constexpr entry k_entries[] = {
    {text::tab_aimbot, icons::id::crosshair},
    {text::tab_visuals, icons::id::eye},
    {text::tab_misc, icons::id::wrench},
    {text::tab_config, icons::id::settings},
};
constexpr int k_entry_count = IM_ARRAYSIZE(k_entries);

struct tab_bar_state
{
    int active = static_cast<int>(tab::visuals);
    motion::spring x;
    motion::spring w;
    color_tween ink[k_entry_count];
};

tab_bar_state& state()
{
    static tab_bar_state s;
    return s;
}

void draw_marker(ImDrawList* dl, const ImRect& bar, float x, float w)
{
    const float bottom = bar.Max.y;
    dl->AddRectFilledMultiColor(
        ImVec2(x, bottom - px(k_glow_h)), ImVec2(x + w, bottom), motion::with_alpha(c_primary, 0.f),
        motion::with_alpha(c_primary, 0.f), motion::with_alpha(c_primary, k_glow_alpha),
        motion::with_alpha(c_primary, k_glow_alpha));
    dl->AddRectFilled(ImVec2(x, bottom - px(k_underline)), ImVec2(x + w, bottom), c_primary);
}
}

text tab_label(tab current)
{
    return k_entries[static_cast<int>(current)].label;
}

tab tab_bar(const ImRect& bar)
{
    tab_bar_state& s = state();
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImDrawList* dl = window->DrawList;
    const float dt = ImGui::GetIO().DeltaTime;
    ImFont* f = font_medium(text_sm);

    ImRect rects[k_entry_count];
    float x = bar.Min.x + px(k_inset);
    for (int i = 0; i < k_entry_count; i++)
    {
        const float label_w = text_width(f, tr(k_entries[i].label));
        const float w = px(k_pad_x) * 2.f + px(k_icon) + px(k_icon_gap) + label_w;
        rects[i] = ImRect(ImVec2(x, bar.Min.y), ImVec2(x + w, bar.Max.y));
        x += w;
    }

    bool hovered[k_entry_count] = {};
    for (int i = 0; i < k_entry_count; i++)
    {
        ImGui::PushID(i);
        const ImGuiID id = claim_item("tab", rects[i]);
        ImGui::PopID();
        bool held = false;
        if (ImGui::ButtonBehavior(rects[i], id, &hovered[i], &held))
            s.active = i;
    }

    const ImRect& active = rects[s.active];
    draw_marker(dl, bar, bar.Min.x + s.x.to(active.Min.x - bar.Min.x, motion::k_spring_layout, dt),
                s.w.to(active.GetWidth(), motion::k_spring_layout, dt));

    for (int i = 0; i < k_entry_count; i++)
    {
        const ImU32 target = i == s.active ? c_primary
                             : hovered[i]  ? c_foreground
                                           : c_muted_foreground;
        const ImU32 ink = s.ink[i].update(target, dt, motion::k_fade);
        const float cy = rects[i].GetCenter().y;
        const float icon_x = rects[i].Min.x + px(k_pad_x);
        icons::draw(k_entries[i].icon, dl, ImVec2(icon_x, cy - px(k_icon) * 0.5f), px(k_icon), ink);
        draw_text(dl, f, ImVec2(icon_x + px(k_icon) + px(k_icon_gap), cy - f->LegacySize * 0.5f),
                  ink, tr(k_entries[i].label));
    }
    return static_cast<tab>(s.active);
}
}
