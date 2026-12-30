#include "ui/motion.h"

#include <cmath>

namespace vexa::motion
{
namespace
{
constexpr float k_epsilon = 1e-6f;
constexpr int k_newton_steps = 8;
constexpr int k_bisection_steps = 20;
constexpr float k_max_dt = 0.1f;
constexpr float k_spring_step = 0.001f;
constexpr float k_rest_distance = 0.0005f;
constexpr float k_rest_velocity = 0.005f;
constexpr float k_settled = 1e6f;
}

float ease::operator()(float t) const
{
    if (t <= 0.f)
        return 0.f;
    if (t >= 1.f)
        return 1.f;

    const float ax = 3.f * x1 - 3.f * x2 + 1.f;
    const float bx = 3.f * x2 - 6.f * x1;
    const float cx = 3.f * x1;

    const float ay = 3.f * y1 - 3.f * y2 + 1.f;
    const float by = 3.f * y2 - 6.f * y1;
    const float cy = 3.f * y1;

    const auto sample_x = [&](float u) { return ((ax * u + bx) * u + cx) * u; };
    const auto sample_dx = [&](float u) { return (3.f * ax * u + 2.f * bx) * u + cx; };

    float u = t;
    for (int i = 0; i < k_newton_steps; i++)
    {
        const float x = sample_x(u) - t;
        if (ImFabs(x) < k_epsilon)
            break;

        const float d = sample_dx(u);
        if (ImFabs(d) < k_epsilon)
            break;

        u -= x / d;
    }

    if (u < 0.f || u > 1.f)
    {
        float lo = 0.f;
        float hi = 1.f;
        u = t;
        for (int i = 0; i < k_bisection_steps; i++)
        {
            const float x = sample_x(u);
            if (ImFabs(x - t) < k_epsilon)
                break;
            if (x < t)
                lo = u;
            else
                hi = u;
            u = (lo + hi) * 0.5f;
        }
    }

    return ((ay * u + by) * u + cy) * u;
}

float spring::to(float target, const spring_cfg& cfg, float dt)
{
    if (!seeded)
    {
        snap(target);
        return value;
    }

    if (dt <= 0.f)
        return value;

    dt = ImMin(dt, k_max_dt);

    const int steps = ImMax(1, static_cast<int>(std::ceil(dt / k_spring_step)));
    const float h = dt / static_cast<float>(steps);

    for (int i = 0; i < steps; i++)
    {
        const float accel = (-cfg.stiffness * (value - target) - cfg.damping * velocity) / cfg.mass;
        velocity += accel * h;
        value += velocity * h;
    }

    const float scale = ImMax(1.f, ImFabs(target));
    if (ImFabs(value - target) < k_rest_distance * scale &&
        ImFabs(velocity) < k_rest_velocity * scale)
        snap(target);

    return value;
}

bool presence::update(bool want, float dt, float exit_duration)
{
    if (want)
    {
        if (!mounted)
        {
            mounted = true;
            in = skip_enter ? k_settled : 0.f;
            exiting = false;
        }
        else if (exiting)
        {
            exiting = false;
            in = 0.f;
        }
    }
    else if (mounted && !exiting)
    {
        exiting = true;
        out = 0.f;
    }

    skip_enter = false;

    if (!mounted)
        return false;

    if (exiting)
    {
        out += dt;
        if (out >= exit_duration)
        {
            mounted = false;
            return false;
        }
    }
    else
        in += dt;

    return true;
}

float fade(spring& s, bool on, float dt)
{
    return ImSaturate(s.to(on ? 1.f : 0.f, k_spring_swap, dt));
}

ImU32 mix(ImU32 a, ImU32 b, float t)
{
    const ImVec4 ca = ImGui::ColorConvertU32ToFloat4(a);
    const ImVec4 cb = ImGui::ColorConvertU32ToFloat4(b);
    return ImGui::ColorConvertFloat4ToU32(ImLerp(ca, cb, ImClamp(t, 0.f, 1.f)));
}

ImU32 with_alpha(ImU32 col, float alpha)
{
    ImVec4 c = ImGui::ColorConvertU32ToFloat4(col);
    c.w *= ImClamp(alpha, 0.f, 1.f);
    return ImGui::ColorConvertFloat4ToU32(c);
}
}
