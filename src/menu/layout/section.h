#pragma once

#include "menu/data/strings.h"
#include "menu/widgets/button.h"
#include "ui/icons.h"

#include "imgui.h"
#include "imgui_internal.h"

#include <span>

namespace vexa::menu
{
inline constexpr int k_dim_depth = 4;

class section final
{
  public:
    section(const ImRect& rect, icons::id icon, text title);
    ~section();

    section(const section&) = delete;
    section& operator=(const section&) = delete;

    void toggle(text label, bool* value);
    void segmented(text label, std::span<const char* const> items, int* value);
    void slider(text label, float* value, float min, float max, const char* format);
    void toggle_slider(text label, bool* value, float* amount, float min, float max,
                       const char* format);
    void keybind(text label, ImGuiKey* key);
    void color(text label, ImU32* value);
    void dropdown(text label, std::span<const char* const> items, int* value);
    bool button(text label, icons::id icon, button_kind kind);
    bool entry(const char* title, const char* subtitle, bool selected, bool active);

    ImRect body() const;

    void begin_scroll();
    void end_scroll();

    void begin_dim(bool dim);
    void end_dim();

  private:
    ImRect next_row(float height);
    float draw_label(const char* text, float x, float center_y) const;
    void draw_value(const char* format, float value, float x, float center_y, bool right) const;

    ImDrawList* dl_ = nullptr;
    float left_ = 0.f;
    float right_ = 0.f;
    float y_ = 0.f;
    float bottom_ = 0.f;
    int dim_marks_[k_dim_depth] = {};
    int dim_depth_ = 0;
    ImRect view_;
    float offset_ = 0.f;
    int scroll_mark_ = -1;
};
}
