#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa
{
struct smooth_scroll
{
    double target = 0.0;
    double animated = 0.0;
    double from = 0.0;
    float t = 0.f;
    bool running = false;

    void scroll_by(double delta, double limit);
    double update(float dt, double limit);
};

float scroll_area(smooth_scroll& state, const ImRect& area, float content_height);
}
