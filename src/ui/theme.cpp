#include "ui/theme.h"

#include "assets/fonts/montserrat_data.h"
#include "ui/typography/font_cache.h"

#include <cmath>

namespace vexa
{
namespace
{
constexpr ImU32 k_label_dark = IM_COL32(0x14, 0x14, 0x14, 0xFF);
constexpr float k_label_switch = 0.6f;

float to_linear(float channel)
{
    return channel <= 0.04045f ? channel / 12.92f : std::pow((channel + 0.055f) / 1.055f, 2.4f);
}
}

ImFont* font_regular(float size)
{
    return fonts.get(montserrat_regular, size);
}

ImFont* font_medium(float size)
{
    return fonts.get(montserrat_medium, size);
}

ImFont* font_semibold(float size)
{
    return fonts.get(montserrat_semibold, size);
}

void set_accent(ImU32 accent)
{
    const ImVec4 c = ImGui::ColorConvertU32ToFloat4(accent);
    const float luminance =
        0.2126f * to_linear(c.x) + 0.7152f * to_linear(c.y) + 0.0722f * to_linear(c.z);
    c_primary = accent;
    c_primary_foreground = luminance > k_label_switch ? k_label_dark : IM_COL32_WHITE;
}
}
