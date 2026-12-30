#include "menu/widgets/bevel.h"

#include "ui/motion.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr float k_edge = 1.f;
constexpr float k_inset_round = 6.f;
constexpr float k_inset_depth = 0.3f;

struct ramp
{
    ImU32 top;
    ImU32 middle;
    ImU32 bottom;
    float middle_at;
};

ImU32 sample(const ramp& r, float t)
{
    if (t <= r.middle_at)
        return motion::mix(r.top, r.middle, t / r.middle_at);
    return motion::mix(r.middle, r.bottom, (t - r.middle_at) / (1.f - r.middle_at));
}

void shade(ImDrawList* dl, int first_vertex, const ImRect& rect, const ramp& r)
{
    const float height = ImMax(rect.GetHeight(), 1.f);
    for (int i = first_vertex; i < dl->VtxBuffer.Size; i++)
    {
        ImDrawVert& v = dl->VtxBuffer[i];
        const float coverage = static_cast<float>((v.col >> IM_COL32_A_SHIFT) & 0xFF) / 255.f;
        v.col =
            motion::with_alpha(sample(r, ImSaturate((v.pos.y - rect.Min.y) / height)), coverage);
    }
}

void fill(ImDrawList* dl, const ImRect& rect, float rounding, ImDrawFlags corners, const ramp& r)
{
    const int first = dl->VtxBuffer.Size;
    dl->AddRectFilled(rect.Min, rect.Max, c_highlight, rounding, corners);
    shade(dl, first, rect, r);
}

void stroke(ImDrawList* dl, const ImRect& rect, float rounding, ImDrawFlags corners, const ramp& r)
{
    const float half = px(k_edge) * 0.5f;
    const int first = dl->VtxBuffer.Size;
    dl->AddRect(rect.Min + ImVec2(half, half), rect.Max - ImVec2(half, half), c_highlight, rounding,
                px(k_edge), corners);
    shade(dl, first, rect, r);
}
}

void raised(ImDrawList* dl, const ImRect& rect, float rounding, ImDrawFlags corners)
{
    fill(dl, rect, rounding, corners,
         {motion::mix(c_card, c_highlight, 0.05f), c_card, motion::mix(c_card, c_shadow, 0.12f),
          0.35f});
    stroke(dl, rect, rounding, corners,
           {motion::mix(c_card, c_highlight, 0.16f), motion::mix(c_card, c_highlight, 0.08f),
            motion::mix(c_card, c_highlight, 0.04f), 0.3f});
}

void inset(ImDrawList* dl, const ImRect& rect)
{
    const float round = px(k_inset_round);
    dl->AddRectFilled(rect.Min, rect.Max, motion::mix(c_background, c_shadow, k_inset_depth),
                      round);
    dl->AddRectFilled(ImVec2(rect.Min.x + round, rect.Min.y),
                      ImVec2(rect.Max.x - round, rect.Min.y + px(1.f)),
                      motion::with_alpha(c_shadow, 0.5f));
    dl->AddRectFilled(ImVec2(rect.Min.x + round, rect.Max.y - px(1.f)),
                      ImVec2(rect.Max.x - round, rect.Max.y), c_border);
}
}
