#include "menu/layout/breadcrumb.h"

#include "ui/icons.h"
#include "ui/primitives.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_text_size = 13.f;
constexpr float k_chevron = 12.f;
constexpr float k_gap = 4.f;
}

void breadcrumb(ImDrawList* dl, const ImVec2& top_left, float height, const char* parent,
                const char* current)
{
    const float cy = top_left.y + height * 0.5f;
    ImFont* muted = font_medium(k_text_size);
    ImFont* strong = font_semibold(k_text_size);

    float x = top_left.x;
    draw_text(dl, muted, ImVec2(x, ImFloor(cy - muted->LegacySize * 0.5f)), c_muted_foreground,
              parent);
    x += text_width(muted, parent) + px(k_gap);
    icons::draw(icons::id::chevron_right, dl, ImVec2(x, cy - px(k_chevron) * 0.5f), px(k_chevron),
                c_muted_foreground);
    x += px(k_chevron) + px(k_gap);
    draw_text(dl, strong, ImVec2(x, ImFloor(cy - strong->LegacySize * 0.5f)), c_foreground,
              current);
}
}
