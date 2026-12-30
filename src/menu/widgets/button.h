#pragma once

#include "ui/icons.h"

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::menu
{
inline constexpr float k_button_h = 32.f;

enum class button_kind
{
    primary,
    secondary,
    destructive,
};

bool button(const char* id, const ImRect& rect, const char* label, icons::id icon,
            button_kind kind);
}
