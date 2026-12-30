#include "menu/widgets/segmented.h"

#include "menu/widgets/item.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/runtime.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_segment_pad = 2.f;
constexpr float k_segment_round = 5.f;
constexpr float k_segment_text = 12.f;
constexpr float k_segment_rule_inset = 5.f;
constexpr int k_max_segments = 8;

struct segmented_state
{
    motion::spring x;
    motion::spring w;
    color_tween ink[k_max_segments];
};
}

bool segmented(const char* id, const ImRect& group, std::span<const char* const> items, int* value)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImDrawList* dl = window->DrawList;
    const float dt = ImGui::GetIO().DeltaTime;
    ImFont* f = font_medium(k_segment_text);
    const int count = ImMin(static_cast<int>(items.size()), k_max_segments);

    const float segment_w =
        (group.GetWidth() - px(k_segment_pad) * 2.f) / static_cast<float>(count);
    dl->AddRectFilled(group.Min, group.Max, motion::mix(c_card, c_shadow, k_well),
                      px(k_segment_round) + px(k_segment_pad));
    dl->AddRect(group.Min, group.Max, c_border, px(k_segment_round) + px(k_segment_pad), px(1.f));

    ImGui::PushID(id);
    ImRect rects[k_max_segments];
    bool hovered[k_max_segments] = {};
    bool changed = false;
    float x = group.Min.x + px(k_segment_pad);
    for (int i = 0; i < count; i++)
    {
        rects[i] = ImRect(ImVec2(x, group.Min.y + px(k_segment_pad)),
                          ImVec2(x + segment_w, group.Max.y - px(k_segment_pad)));
        x += segment_w;
        ImGui::PushID(i);
        const ImGuiID item_id = claim_item("segment", rects[i]);
        ImGui::PopID();
        bool held = false;
        if (ImGui::ButtonBehavior(rects[i], item_id, &hovered[i], &held) && *value != i)
        {
            *value = i;
            changed = true;
        }
    }
    segmented_state* s = ui_runtime::animation_state<segmented_state>(window->GetID("state"));
    ImGui::PopID();

    const ImRect& active = rects[ImClamp(*value, 0, count - 1)];
    const float ax = group.Min.x + s->x.to(active.Min.x - group.Min.x, motion::k_spring_layout, dt);
    const float aw = s->w.to(active.GetWidth(), motion::k_spring_layout, dt);

    for (int i = 1; i < count; i++)
        dl->AddRectFilled(
            ImVec2(rects[i].Min.x, rects[i].Min.y + px(k_segment_rule_inset)),
            ImVec2(rects[i].Min.x + px(1.f), rects[i].Max.y - px(k_segment_rule_inset)), c_border);
    dl->AddRectFilled(ImVec2(ax, active.Min.y), ImVec2(ax + aw, active.Max.y), c_primary,
                      px(k_segment_round));

    for (int i = 0; i < count; i++)
    {
        const ImU32 ink = s->ink[i].update(i == *value  ? c_primary_foreground
                                           : hovered[i] ? c_foreground
                                                        : c_muted_foreground,
                                           dt, motion::k_fade);
        const ImVec2 size = f->CalcTextSizeA(f->LegacySize, FLT_MAX, 0.f, items[i]);
        draw_text(dl, f, ImFloor(rects[i].GetCenter() - size * 0.5f), ink, items[i]);
    }
    return changed;
}
}
