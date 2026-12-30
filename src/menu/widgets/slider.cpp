#include "menu/widgets/slider.h"

#include "menu/widgets/item.h"
#include "ui/motion.h"
#include "ui/runtime.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_slider_track = 3.f;
constexpr float k_slider_knob = 12.f;
constexpr float k_slider_grow = 1.2f;

struct slider_state
{
    motion::spring grow{.value = 1.f, .seeded = true};
};
}

bool slider(const char* id, const ImRect& rect, float* value, float min, float max)
{
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const float dt = ImGui::GetIO().DeltaTime;

    const ImGuiID item_id = claim_item(id, rect);
    bool hovered = false, held = false;
    ImGui::ButtonBehavior(rect, item_id, &hovered, &held);

    const float knob_r = px(k_slider_knob) * 0.5f;
    const float left = rect.Min.x + knob_r;
    const float width = ImMax(rect.GetWidth() - knob_r * 2.f, 1.f);
    bool changed = false;
    if (held)
    {
        const float t = ImSaturate((ImGui::GetIO().MousePos.x - left) / width);
        const float next = min + (max - min) * t;
        changed = next != *value;
        *value = next;
    }

    slider_state* s = ui_runtime::animation_state<slider_state>(item_id);
    const float grow =
        s->grow.to(held || hovered ? k_slider_grow : 1.f, motion::k_spring_press, dt);

    const float t = ImSaturate((*value - min) / (max - min));
    const float cy = rect.GetCenter().y;
    const float half = px(k_slider_track) * 0.5f;
    dl->AddRectFilled(ImVec2(rect.Min.x, cy - half), ImVec2(rect.Max.x, cy + half),
                      motion::mix(c_card, c_highlight, k_track_off), half);
    const float knob_x = left + width * t;
    dl->AddRectFilled(ImVec2(rect.Min.x, cy - half), ImVec2(knob_x, cy + half), c_primary, half);
    dl->AddCircleFilled(ImVec2(knob_x, cy), knob_r * grow, c_foreground);
    return changed;
}
}
