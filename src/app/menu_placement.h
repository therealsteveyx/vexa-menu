#pragma once

#include "imgui.h"

#include <windows.h>

namespace vexa::app
{
class menu_placement final
{
  public:
    explicit menu_placement(HWND window);

    ImVec2 update();
    void try_begin_drag();

    [[nodiscard]] bool dragging() const noexcept;

  private:
    [[nodiscard]] ImVec2 cursor() const;

    HWND window_ = nullptr;
    ImVec2 origin_;
    ImVec2 grab_origin_;
    ImVec2 grab_cursor_;
    bool placed_ = false;
    bool dragging_ = false;
};
}
