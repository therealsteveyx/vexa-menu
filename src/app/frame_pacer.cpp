#include "app/frame_pacer.h"

#include <algorithm>

namespace vexa::app
{
namespace
{
constexpr LONGLONG k_spin_divisor = 2000;
constexpr LONGLONG k_timer_units_per_second = 10'000'000;
constexpr LONGLONG k_ms_per_second = 1000;

LONGLONG counter()
{
    LARGE_INTEGER value{};
    ::QueryPerformanceCounter(&value);
    return value.QuadPart;
}

LONGLONG counter_frequency()
{
    LARGE_INTEGER value{};
    ::QueryPerformanceFrequency(&value);
    return value.QuadPart;
}
}

frame_pacer::frame_pacer()
    : timer_(::CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION,
                                      TIMER_ALL_ACCESS)),
      frequency_(counter_frequency()), next_(counter())
{
}

frame_pacer::~frame_pacer()
{
    if (timer_)
        ::CloseHandle(timer_);
}

void frame_pacer::wait(float fps)
{
    const auto period = static_cast<LONGLONG>(static_cast<double>(frequency_) / std::max(fps, 1.f));
    next_ += period;

    LONGLONG now = counter();
    if (now >= next_)
    {
        if (now - next_ > period)
            next_ = now;
        return;
    }

    sleep_for(next_ - now - frequency_ / k_spin_divisor);
    while (now < next_)
    {
        YieldProcessor();
        now = counter();
    }
}

void frame_pacer::sleep_for(LONGLONG ticks) const
{
    if (ticks <= 0)
        return;

    if (!timer_)
    {
        ::Sleep(static_cast<DWORD>(ticks * k_ms_per_second / frequency_));
        return;
    }

    LARGE_INTEGER due{};
    due.QuadPart = -ticks * k_timer_units_per_second / frequency_;
    ::SetWaitableTimer(timer_, &due, 0, nullptr, nullptr, FALSE);
    ::WaitForSingleObject(timer_, INFINITE);
}
}
