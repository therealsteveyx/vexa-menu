#include "ui/primitives.h"

#include "ui/motion.h"
#include "ui/theme.h"

#include <cmath>

namespace vexa
{
namespace
{
constexpr int k_blur_taps = 9;
constexpr float k_min_blur = 0.25f;
constexpr float k_min_blur_weight = 0.004f;
constexpr float k_shadow_drop = 2.f;
constexpr float k_shadow_step = 1.5f;
}

float text_width(ImFont* f, const char* s)
{
    if (!f || !s || !*s)
        return 0.f;
    return f->CalcTextSizeA(f->LegacySize, FLT_MAX, 0.f, s).x;
}

void draw_text(ImDrawList* dl, ImFont* f, const ImVec2& pos, ImU32 col, const char* s)
{
    if (!f || !s || (col & IM_COL32_A_MASK) == 0)
        return;
    dl->AddText(f, f->LegacySize, pos, col, s);
}

void draw_text_blur(ImDrawList* dl, ImFont* f, const ImVec2& pos, ImU32 col, const char* s,
                    float blur)
{
    if (!f || !s || (col & IM_COL32_A_MASK) == 0)
        return;

    if (blur < k_min_blur)
    {
        draw_text(dl, f, pos, col, s);
        return;
    }

    const float sigma = ImMax(blur * 0.85f, 0.01f);
    const float step = blur * 0.5f;
    float weights[k_blur_taps];
    for (int i = 0; i < k_blur_taps; i++)
    {
        const float d = static_cast<float>(i - k_blur_taps / 2) * step;
        weights[i] = std::exp(-(d * d) / (2.f * sigma * sigma));
    }

    float total = 0.f;
    for (const float wy : weights)
        for (const float wx : weights)
            total += wx * wy;

    for (int y = 0; y < k_blur_taps; y++)
        for (int x = 0; x < k_blur_taps; x++)
        {
            const float weight = (weights[x] * weights[y]) / total;
            if (weight < k_min_blur_weight)
                continue;
            const ImVec2 offset(static_cast<float>(x - k_blur_taps / 2) * step,
                                static_cast<float>(y - k_blur_taps / 2) * step);
            dl->AddText(f, f->LegacySize, pos + offset, motion::with_alpha(col, weight), s);
        }
}

void drop_shadow(ImDrawList* dl, const ImVec2& min, const ImVec2& max, float rounding, int layers,
                 float alpha)
{
    const ImU32 col = motion::with_alpha(c_shadow, alpha);
    if ((col & IM_COL32_A_MASK) == 0)
        return;

    const ImVec2 drop(0.f, px(k_shadow_drop));
    for (int i = 1; i <= layers; i++)
    {
        const ImVec2 grow = px(k_shadow_step, k_shadow_step) * static_cast<float>(i);
        dl->AddRectFilled(min - grow + drop, max + grow + drop, col, rounding + grow.x);
    }
}

ImU32 color_tween::update(ImU32 target, float dt, float duration)
{
    const ImVec4 want = ImGui::ColorConvertU32ToFloat4(target);

    if (!seeded)
    {
        current = from = to = want;
        seeded = true;
        t = duration;
        return target;
    }

    if (want.x != to.x || want.y != to.y || want.z != to.z || want.w != to.w)
    {
        from = current;
        to = want;
        t = 0.f;
    }

    t += dt;
    const float p = duration > 0.f ? ImClamp(t / duration, 0.f, 1.f) : 1.f;
    current = ImLerp(from, to, motion::k_ease_standard(p));

    return ImGui::ColorConvertFloat4ToU32(current);
}

int vertex_mark(const ImDrawList* dl)
{
    return dl ? dl->VtxBuffer.Size : 0;
}

void rotate_vertices(ImDrawList* dl, int first_vertex, float radians, const ImVec2& center)
{
    if (!dl || radians == 0.f)
        return;

    const float sine = ImSin(radians);
    const float cosine = ImCos(radians);
    for (int i = ImMax(first_vertex, 0); i < dl->VtxBuffer.Size; i++)
    {
        ImVec2& p = dl->VtxBuffer[i].pos;
        const float x = p.x - center.x;
        const float y = p.y - center.y;
        p = ImVec2(center.x + x * cosine - y * sine, center.y + x * sine + y * cosine);
    }
}

void translate_vertices(ImDrawList* dl, int first_vertex, const ImVec2& offset)
{
    if (!dl || (offset.x == 0.f && offset.y == 0.f))
        return;

    for (int i = ImMax(first_vertex, 0); i < dl->VtxBuffer.Size; i++)
        dl->VtxBuffer[i].pos += offset;
}

void scale_vertices(ImDrawList* dl, int first_vertex, float scale, const ImVec2& center)
{
    if (!dl || scale == 1.f)
        return;

    for (int i = ImMax(first_vertex, 0); i < dl->VtxBuffer.Size; i++)
    {
        ImVec2& p = dl->VtxBuffer[i].pos;
        p = center + (p - center) * scale;
    }
}

void fade_vertices(ImDrawList* dl, int first_vertex, float alpha)
{
    if (!dl || alpha >= 1.f)
        return;

    const float a = ImClamp(alpha, 0.f, 1.f);
    for (int i = ImMax(first_vertex, 0); i < dl->VtxBuffer.Size; i++)
    {
        ImU32& col = dl->VtxBuffer[i].col;
        const ImU32 channel = (col >> IM_COL32_A_SHIFT) & 0xFF;
        col = (col & ~IM_COL32_A_MASK) |
              (static_cast<ImU32>(static_cast<float>(channel) * a + 0.5f) << IM_COL32_A_SHIFT);
    }
}
}
