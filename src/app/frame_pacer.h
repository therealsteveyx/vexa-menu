#pragma once

#include <windows.h>

namespace vexa::app
{
class frame_pacer final
{
  public:
    frame_pacer();
    ~frame_pacer();

    frame_pacer(const frame_pacer&) = delete;
    frame_pacer& operator=(const frame_pacer&) = delete;

    void wait(float fps);

  private:
    void sleep_for(LONGLONG ticks) const;

    HANDLE timer_ = nullptr;
    LONGLONG frequency_ = 1;
    LONGLONG next_ = 0;
};
}
