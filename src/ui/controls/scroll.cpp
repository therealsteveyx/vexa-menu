#include "ui/controls/scroll.h"

#include "ui/motion.h"
#include "ui/theme.h"

#include <cmath>

namespace vexa
{
namespace
{
constexpr float k_duration = 1.2f;
constexpr float k_px_per_notch = 100.f;

float ease_scroll(float t)
{
    return ImMin(1.f, 1.001f - std::pow(2.f, -10.f * t));
}
}

void smooth_scroll::scroll_by(double delta, double limit)
{
    target = ImClamp(target + delta, 0.0, limit);
    from = animated;
    t = 0.f;
    running = true;
}

double smooth_scroll::update(float dt, double limit)
{
    target = ImClamp(target, 0.0, limit);
    if (running)
    {
        t += dt;
        const float p = ImClamp(t / k_duration, 0.f, 1.f);
        animated = from + (target - from) * static_cast<double>(ease_scroll(p));
        if (p >= 1.f)
        {
            animated = target;
            running = false;
        }
    }
    else
        animated = target;

    animated = ImClamp(animated, 0.0, limit);
    return animated;
}

float scroll_area(smooth_scroll& state, const ImRect& area, float content_height)
{
    const ImGuiIO& io = ImGui::GetIO();
    const double limit = static_cast<double>(ImMax(content_height - area.GetHeight(), 0.f));

    if (limit > 0.0 && io.MouseWheel != 0.f && area.Contains(io.MousePos))
        state.scroll_by(-static_cast<double>(io.MouseWheel) * k_px_per_notch, limit);

    return static_cast<float>(state.update(io.DeltaTime, limit));
}
}
