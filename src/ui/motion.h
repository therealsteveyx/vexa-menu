#pragma once

#include "imgui.h"
#include "imgui_internal.h"

namespace vexa::motion
{
struct ease
{
    float x1;
    float y1;
    float x2;
    float y2;

    float operator()(float t) const;
};

inline constexpr ease k_ease_out{0.16f, 1.f, 0.3f, 1.f};
inline constexpr ease k_ease_standard{0.4f, 0.f, 0.2f, 1.f};

inline constexpr float k_fade = 0.15f;

struct spring_cfg
{
    float stiffness;
    float damping;
    float mass;
};

inline constexpr spring_cfg k_spring_press{500.f, 30.f, 0.6f};
inline constexpr spring_cfg k_spring_swap{460.f, 30.f, 0.55f};
inline constexpr spring_cfg k_spring_layout{360.f, 32.f, 0.6f};
inline constexpr spring_cfg k_spring_flip{260.f, 18.f, 1.f};

struct spring
{
    float value = 0.f;
    float velocity = 0.f;
    bool seeded = false;

    void snap(float v)
    {
        value = v;
        velocity = 0.f;
        seeded = true;
    }

    float to(float target, const spring_cfg& cfg, float dt);
};

struct presence
{
    bool mounted = false;
    bool exiting = false;
    float in = 0.f;
    float out = 0.f;
    bool skip_enter = true;

    bool update(bool want, float dt, float exit_duration);
};

inline float lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

float fade(spring& s, bool on, float dt);
ImU32 mix(ImU32 a, ImU32 b, float t);
ImU32 with_alpha(ImU32 col, float alpha);
}
