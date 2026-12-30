#pragma once

#include "ui/runtime.h"

#include "imgui.h"

namespace vexa
{
inline constexpr ImU32 c_brand = IM_COL32(0x2F, 0x6B, 0xFF, 0xFF);

inline constexpr ImU32 c_background = IM_COL32(0x15, 0x15, 0x15, 0xFF);
inline constexpr ImU32 c_foreground = IM_COL32(0xF2, 0xF2, 0xF2, 0xFF);
inline constexpr ImU32 c_card = IM_COL32(0x1C, 0x1C, 0x1C, 0xFF);
inline constexpr ImU32 c_muted_foreground = IM_COL32(0x86, 0x86, 0x86, 0xFF);
inline constexpr ImU32 c_border = IM_COL32(0xFF, 0xFF, 0xFF, 0x0D);
inline constexpr ImU32 c_border_strong = IM_COL32(0xFF, 0xFF, 0xFF, 0x1A);
inline ImU32 c_primary = c_brand;
inline ImU32 c_primary_foreground = IM_COL32(0xFF, 0xFF, 0xFF, 0xFF);

inline constexpr ImU32 c_destructive = IM_COL32(0xEE, 0x34, 0x3B, 0xFF);
inline constexpr ImU32 c_shadow = IM_COL32(0x00, 0x00, 0x00, 0xFF);
inline constexpr ImU32 c_highlight = IM_COL32(0xFF, 0xFF, 0xFF, 0xFF);

void set_accent(ImU32 accent);

inline constexpr float k_well = 0.12f;
inline constexpr float k_track_off = 0.07f;

inline constexpr float text_sm = 14.f;

inline float px(float v)
{
    return v * ui_runtime::scale;
}

inline ImVec2 px(float x, float y)
{
    return ImVec2(x * ui_runtime::scale, y * ui_runtime::scale);
}

ImFont* font_regular(float size);
ImFont* font_medium(float size);
ImFont* font_semibold(float size);
}
