#include "app/hit_region.h"

#include "imgui.h"
#include "imgui_internal.h"

#include <cfloat>
#include <cstring>
#include <utility>

namespace vexa::app
{
namespace
{
bool same_rects(const std::vector<RECT>& a, const std::vector<RECT>& b)
{
    return a.size() == b.size() &&
           (a.empty() || std::memcmp(a.data(), b.data(), a.size() * sizeof(RECT)) == 0);
}

RECT bounds(const ImDrawList& list, const ImVec2& display_pos)
{
    ImVec2 lo(FLT_MAX, FLT_MAX);
    ImVec2 hi(-FLT_MAX, -FLT_MAX);
    for (const ImDrawVert& vertex : list.VtxBuffer)
    {
        lo = ImMin(lo, vertex.pos);
        hi = ImMax(hi, vertex.pos);
    }
    lo -= display_pos;
    hi -= display_pos;
    return RECT{static_cast<LONG>(ImFloor(lo.x)), static_cast<LONG>(ImFloor(lo.y)),
                static_cast<LONG>(ImCeil(hi.x)), static_cast<LONG>(ImCeil(hi.y))};
}
}

hit_region::hit_region(HWND window) : window_(window) {}

void hit_region::update(const ImDrawData* data, bool whole_window)
{
    if (whole_window)
    {
        if (!rects_.empty())
        {
            ::SetWindowRgn(window_, nullptr, FALSE);
            rects_.clear();
        }
        return;
    }

    std::vector<RECT> rects;
    for (const ImDrawList* list : data->CmdLists)
        if (list->VtxBuffer.Size > 0)
            rects.push_back(bounds(*list, data->DisplayPos));
    if (same_rects(rects, rects_))
        return;

    HRGN region = ::CreateRectRgn(0, 0, 0, 0);
    for (const RECT& rect : rects)
    {
        HRGN part = ::CreateRectRgnIndirect(&rect);
        ::CombineRgn(region, region, part, RGN_OR);
        ::DeleteObject(part);
    }
    if (!::SetWindowRgn(window_, region, FALSE))
        ::DeleteObject(region);
    rects_ = std::move(rects);
}
}
