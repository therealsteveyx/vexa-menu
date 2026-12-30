#include "menu/widgets/keybind.h"

#include "menu/data/strings.h"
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
constexpr float k_keybind_pad = 10.f;
constexpr float k_keybind_min = 56.f;
constexpr float k_keybind_round = 5.f;
constexpr float k_keybind_text = 12.f;
constexpr float k_keybind_icon = 13.f;
constexpr float k_keybind_gap = 6.f;
constexpr int k_listen_dots = 3;
constexpr float k_listen_dot = 2.f;
constexpr float k_listen_gap = 7.f;
constexpr float k_listen_lift = 2.5f;
constexpr float k_listen_speed = 7.f;
constexpr float k_listen_phase = 0.9f;

ImGuiID g_listening = 0;
int g_listen_frame = -1;

struct keybind_state
{
    motion::spring listen{.seeded = true};
    color_tween ink;
    color_tween edge;
};

bool is_mouse(ImGuiKey key)
{
    return key >= ImGuiKey_MouseLeft && key <= ImGuiKey_MouseX2;
}

bool is_wheel(ImGuiKey key)
{
    return key == ImGuiKey_MouseWheelX || key == ImGuiKey_MouseWheelY;
}

const char* key_label(ImGuiKey key)
{
    switch (key)
    {
    case ImGuiKey_None:
        return tr(text::none_key);
    case ImGuiKey_MouseLeft:
        return "Mouse 1";
    case ImGuiKey_MouseRight:
        return "Mouse 2";
    case ImGuiKey_MouseMiddle:
        return "Mouse 3";
    case ImGuiKey_MouseX1:
        return "Mouse 4";
    case ImGuiKey_MouseX2:
        return "Mouse 5";
    default:
        return ImGui::GetKeyName(key);
    }
}

bool capture_key(ImGuiKey* key)
{
    for (int k = ImGuiKey_NamedKey_BEGIN; k < ImGuiKey_NamedKey_END; k++)
    {
        const auto candidate = static_cast<ImGuiKey>(k);
        if (candidate == ImGuiKey_MouseLeft || is_wheel(candidate) ||
            !ImGui::IsKeyPressed(candidate, false))
            continue;
        g_listening = 0;
        if (candidate == ImGuiKey_Escape)
            return false;
        *key = candidate;
        return true;
    }
    return false;
}

void draw_listening(ImDrawList* dl, const ImVec2& center, float alpha)
{
    const float t = static_cast<float>(ImGui::GetTime()) * k_listen_speed;
    for (int i = 0; i < k_listen_dots; i++)
    {
        const float wave = 0.5f + 0.5f * ImSin(t - static_cast<float>(i) * k_listen_phase);
        const float dx = (static_cast<float>(i) - (k_listen_dots - 1) * 0.5f) * px(k_listen_gap);
        dl->AddCircleFilled(ImVec2(center.x + dx, center.y - px(k_listen_lift) * wave),
                            px(k_listen_dot),
                            motion::with_alpha(c_primary, alpha * (0.45f + 0.55f * wave)));
    }
}
}

bool keybind_listening()
{
    return g_listening != 0;
}

bool keybind(const char* id, const ImVec2& top_right, ImGuiKey* key)
{
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const float dt = ImGui::GetIO().DeltaTime;
    const ImGuiID item_id = ImGui::GetCurrentWindow()->GetID(id);

    const bool changed =
        g_listening == item_id && ImGui::GetFrameCount() > g_listen_frame && capture_key(key);

    const char* name = key_label(*key);
    ImFont* f = font_medium(k_keybind_text);
    const float text_w = text_width(f, name);
    const float content = px(k_keybind_icon) + px(k_keybind_gap) + text_w;
    const float w = ImMax(content + px(k_keybind_pad) * 2.f, px(k_keybind_min));
    const ImRect rect(ImVec2(top_right.x - w, top_right.y),
                      ImVec2(top_right.x, top_right.y + px(k_keybind_h)));
    claim_item(id, rect);
    bool hovered = false, held = false;
    if (ImGui::ButtonBehavior(rect, item_id, &hovered, &held))
    {
        g_listening = g_listening == item_id ? 0 : item_id;
        g_listen_frame = ImGui::GetFrameCount();
    }
    if (g_listening == item_id && ImGui::GetFrameCount() > g_listen_frame &&
        ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !rect.Contains(ImGui::GetIO().MousePos))
        g_listening = 0;

    keybind_state* s = ui_runtime::animation_state<keybind_state>(item_id);
    const bool active = g_listening == item_id;
    const float listen = ImSaturate(s->listen.to(active ? 1.f : 0.f, motion::k_spring_swap, dt));
    const ImU32 ink =
        s->ink.update(hovered ? c_foreground : c_muted_foreground, dt, motion::k_fade);
    const ImU32 edge = s->edge.update(hovered ? c_border_strong : c_border, dt, motion::k_fade);

    dl->AddRectFilled(rect.Min, rect.Max, motion::mix(c_card, c_shadow, k_well),
                      px(k_keybind_round));
    dl->AddRect(rect.Min, rect.Max, edge, px(k_keybind_round), px(1.f));

    const ImVec2 center = rect.GetCenter();
    const float x = ImFloor(center.x - content * 0.5f);
    if (listen < 1.f)
    {
        const ImU32 shown = motion::with_alpha(ink, 1.f - listen);
        icons::draw(is_mouse(*key) ? icons::id::mouse : icons::id::keyboard, dl,
                    ImVec2(x, center.y - px(k_keybind_icon) * 0.5f), px(k_keybind_icon), shown);
        draw_text(dl, f,
                  ImVec2(x + px(k_keybind_icon) + px(k_keybind_gap),
                         ImFloor(center.y - f->LegacySize * 0.5f)),
                  shown, name);
    }
    if (listen > 0.f)
        draw_listening(dl, center, listen);
    return changed;
}
}
