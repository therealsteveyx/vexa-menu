#include "menu/previews/bone_picker.h"

#include "menu/data/strings.h"
#include "menu/previews/figure.h"
#include "menu/widgets/bevel.h"
#include "menu/widgets/item.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/runtime.h"
#include "ui/theme.h"

#include <cstring>

namespace vexa::menu
{
namespace
{
constexpr float k_selected_alpha = 0.6f;
constexpr float k_hover_alpha = 0.08f;
constexpr float k_label_size = 12.f;
constexpr float k_label_y = 326.f;
constexpr int k_summary_names = 2;

struct region
{
    ImRect areas[2];
    text label;
};

const region k_regions[] = {
    {{ImRect(ImVec2(130.f, 58.f), ImVec2(170.f, 98.f))}, text::head},
    {{ImRect(ImVec2(140.f, 98.f), ImVec2(160.f, 107.f))}, text::neck},
    {{ImRect(ImVec2(121.f, 107.f), ImVec2(179.f, 165.f))}, text::chest},
    {{ImRect(ImVec2(94.f, 108.f), ImVec2(121.f, 226.f)),
      ImRect(ImVec2(179.f, 108.f), ImVec2(206.f, 226.f))},
     text::arms},
    {{ImRect(ImVec2(124.f, 165.f), ImVec2(176.f, 212.f))}, text::pelvis},
    {{ImRect(ImVec2(124.f, 212.f), ImVec2(176.f, 300.f))}, text::legs},
    {{ImRect(ImVec2(116.f, 300.f), ImVec2(184.f, 316.f))}, text::feet},
};
constexpr int k_region_count = IM_ARRAYSIZE(k_regions);

struct picker_state
{
    motion::spring selected[k_region_count];
    motion::spring hovered[k_region_count];
};

void draw_summary(ImDrawList* dl, const ImVec2& at, unsigned bones)
{
    char label[96] = {};
    int shown = 0;
    int hidden = 0;
    for (int i = 0; i < k_region_count; i++)
    {
        if ((bones & (1u << i)) == 0u)
            continue;
        if (shown < k_summary_names)
        {
            ImStrncpy(label + std::strlen(label), shown == 0 ? "" : ", ",
                      sizeof(label) - std::strlen(label));
            ImStrncpy(label + std::strlen(label), tr(k_regions[i].label),
                      sizeof(label) - std::strlen(label));
            shown++;
        }
        else
            hidden++;
    }
    if (hidden > 0)
        ImFormatString(label + std::strlen(label), sizeof(label) - std::strlen(label), " +%d",
                       hidden);

    ImFont* f = font_semibold(k_label_size);
    const float w = text_width(f, label);
    draw_text(dl, f, ImFloor(ImVec2(at.x - w * 0.5f, at.y)), c_primary, label);
}

picker_state& state()
{
    static picker_state s;
    return s;
}
}

bool bone_picker(ImDrawList* dl, const ImRect& rect, unsigned* bones)
{
    picker_state& s = state();
    const float dt = ImGui::GetIO().DeltaTime;
    inset(dl, rect);

    const figure::view v = figure::fit(rect);
    figure::draw(dl, v);

    const ImGuiID id = claim_item("bone_picker", rect);
    bool hovered_area = false, held = false;
    const bool pressed = ImGui::ButtonBehavior(rect, id, &hovered_area, &held);

    int hovered = -1;
    if (hovered_area)
    {
        const ImVec2 p = (ImGui::GetIO().MousePos - v.origin) / v.scale;
        if (figure::contains(p))
            for (int i = 0; i < k_region_count; i++)
                for (const ImRect& area : k_regions[i].areas)
                    if (area.GetArea() > 0.f && area.Contains(p))
                        hovered = i;
    }
    if (hovered >= 0)
        ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);

    bool changed = false;
    if (pressed && hovered >= 0)
    {
        const unsigned next = *bones ^ (1u << hovered);
        if (next != 0u)
        {
            *bones = next;
            changed = true;
        }
    }

    const ImU32 body = figure::body_color();
    for (int i = 0; i < k_region_count; i++)
    {
        const bool selected = (*bones & (1u << i)) != 0u;
        const float selected_a = motion::fade(s.selected[i], selected, dt);
        const float hovered_a = motion::fade(s.hovered[i], hovered == i && !selected, dt);
        if (hovered_a <= 0.f && selected_a <= 0.f)
            continue;
        const ImU32 lit = motion::mix(body, c_highlight, k_hover_alpha * hovered_a);
        const ImU32 col = motion::mix(lit, c_primary, k_selected_alpha * selected_a);
        for (const ImRect& area : k_regions[i].areas)
            if (area.GetArea() > 0.f)
                figure::fill_region(dl, v, area, col);
    }

    draw_summary(dl, v.at(ImVec2(150.f, k_label_y)), *bones);
    return changed;
}
}
