#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::svg
{
struct sub_path
{
    ImVector<ImVec2> points;
    bool closed = false;
};

struct shape
{
    ImVector<sub_path> subs;
};

const shape& path(const char* d);
const shape& circle(float cx, float cy, float r);
const shape& rounded_rect(float x, float y, float w, float h, float rx);

void stroke(ImDrawList* dl, const shape& s, const ImVec2& origin, float scale, ImU32 col,
            float width);
}
