#include "menu/widgets/toggle.h"

#include "menu/widgets/item.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/runtime.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_knob = 12.f;
constexpr float k_knob_inset = 3.f;

struct toggle_state
{
    motion::spring position;
    color_tween track;
    color_tween knob;
};
}

bool toggle(const char* id, const ImVec2& top_left, bool* value)
{
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const float dt = ImGui::GetIO().DeltaTime;
    const ImRect rect(top_left, top_left + px(k_toggle_w, k_toggle_h));

    const ImGuiID item_id = claim_item(id, rect);
    bool hovered = false, held = false;
    const bool pressed = ImGui::ButtonBehavior(rect, item_id, &hovered, &held);
    if (pressed)
        *value = !*value;

    toggle_state* s = ui_runtime::animation_state<toggle_state>(item_id);
    const float t = s->position.to(*value ? 1.f : 0.f, motion::k_spring_layout, dt);

    const ImU32 track = s->track.update(
        *value ? c_primary : motion::mix(c_card, c_highlight, k_track_off), dt, motion::k_fade);
    const ImU32 knob = s->knob.update(*value ? c_primary_foreground
                                             : (hovered ? c_foreground : c_muted_foreground),
                                      dt, motion::k_fade);

    dl->AddRectFilled(rect.Min, rect.Max, track, rect.GetHeight() * 0.5f);
    const float travel = rect.GetWidth() - px(k_knob) - px(k_knob_inset) * 2.f;
    const ImVec2 center(rect.Min.x + px(k_knob_inset) + px(k_knob) * 0.5f + travel * t,
                        rect.GetCenter().y);
    dl->AddCircleFilled(center, px(k_knob) * 0.5f, knob);
    return pressed;
}
}
