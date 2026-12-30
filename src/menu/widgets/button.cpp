#include "menu/widgets/button.h"

#include "menu/widgets/item.h"
#include "ui/icons.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/runtime.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_button_round = 6.f;
constexpr float k_button_text = 13.f;
constexpr float k_button_icon = 14.f;
constexpr float k_button_gap = 8.f;
constexpr float k_button_press = 0.97f;
constexpr float k_button_fill = 0.05f;
constexpr float k_button_hover = 0.1f;

struct button_state
{
    motion::spring press{.value = 1.f, .seeded = true};
    color_tween fill;
};
}

bool button(const char* id, const ImRect& rect, const char* label, icons::id icon, button_kind kind)
{
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const float dt = ImGui::GetIO().DeltaTime;
    const ImGuiID item_id = claim_item(id, rect);
    bool hovered = false, held = false;
    const bool pressed = ImGui::ButtonBehavior(rect, item_id, &hovered, &held);

    button_state* s = ui_runtime::animation_state<button_state>(item_id);
    const float scale = s->press.to(held ? k_button_press : 1.f, motion::k_spring_press, dt);

    const bool primary = kind == button_kind::primary;
    const ImU32 base = primary ? c_primary : motion::mix(c_card, c_highlight, k_button_fill);
    const ImU32 lit = primary ? motion::mix(c_primary, c_highlight, k_button_hover)
                              : motion::mix(c_card, c_highlight, k_button_hover);
    const ImU32 fill = s->fill.update(hovered ? lit : base, dt, motion::k_fade);
    const ImU32 ink = primary                            ? c_primary_foreground
                      : kind == button_kind::destructive ? c_destructive
                                                         : c_foreground;

    const ImVec2 center = rect.GetCenter();
    const ImVec2 half = rect.GetSize() * (0.5f * scale);
    dl->AddRectFilled(center - half, center + half, fill, px(k_button_round));
    if (!primary)
        dl->AddRect(center - half, center + half, c_border, px(k_button_round), px(1.f));

    ImFont* f = font_medium(k_button_text);
    const float text_w = text_width(f, label);
    const float content = px(k_button_icon) + px(k_button_gap) + text_w;
    const float x = ImFloor(center.x - content * 0.5f);
    icons::draw(icon, dl, ImVec2(x, center.y - px(k_button_icon) * 0.5f), px(k_button_icon), ink);
    draw_text(
        dl, f,
        ImVec2(x + px(k_button_icon) + px(k_button_gap), ImFloor(center.y - f->LegacySize * 0.5f)),
        ink, label);
    return pressed;
}
}
