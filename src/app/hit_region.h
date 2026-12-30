#pragma once

#include <windows.h>

#include <vector>

struct ImDrawData;

namespace vexa::app
{
class hit_region final
{
  public:
    explicit hit_region(HWND window);

    void update(const ImDrawData* data, bool whole_window);

  private:
    HWND window_ = nullptr;
    std::vector<RECT> rects_;
};
}
