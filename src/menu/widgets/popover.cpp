#include "menu/widgets/popover.h"

#include "menu/widgets/bevel.h"
#include "ui/primitives.h"
#include "ui/theme.h"

namespace vexa::menu
{
namespace
{
constexpr int k_shadow_layers = 6;
constexpr float k_shadow_alpha = 0.063f;
constexpr float k_rise = 4.f;
constexpr unsigned int k_batch = 3 * 4096;

struct layer
{
    ImDrawList list{nullptr};
    int frame = -1;
    int mark = 0;
    ImDrawList* host = nullptr;
    ImRect host_clip;
};

layer g_layer;
}

ImDrawList* begin_popover()
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImDrawList& list = g_layer.list;
    if (g_layer.frame != ImGui::GetFrameCount())
    {
        g_layer.frame = ImGui::GetFrameCount();
        list._SetDrawListSharedData(ImGui::GetDrawListSharedData());
        list._ResetForNewFrame();
        list.PushTexture(ImGui::GetIO().Fonts->TexRef);
        list.PushClipRect(window->InnerClipRect.Min, window->InnerClipRect.Max);
    }
    g_layer.host = window->DrawList;
    g_layer.host_clip = window->ClipRect;
    g_layer.mark = vertex_mark(&list);
    window->DrawList = &list;
    window->ClipRect = list._ClipRectStack.back();
    return &list;
}

void end_popover(float t)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    ImDrawList& list = g_layer.list;
    fade_vertices(&list, g_layer.mark, t);
    translate_vertices(&list, g_layer.mark, ImVec2(0.f, -px(k_rise) * (1.f - t)));
    window->DrawList = g_layer.host;
    window->ClipRect = g_layer.host_clip;
}

void popover_panel(ImDrawList* dl, const ImRect& rect, float rounding)
{
    drop_shadow(dl, rect.Min, rect.Max, rounding, k_shadow_layers, k_shadow_alpha);
    raised(dl, rect, rounding);
}

bool clicked_outside(const ImRect& panel, const ImRect& trigger, int opened_frame)
{
    const ImVec2 mouse = ImGui::GetIO().MousePos;
    return ImGui::IsMouseClicked(ImGuiMouseButton_Left) && !panel.Contains(mouse) &&
           !trigger.Contains(mouse) && ImGui::GetFrameCount() > opened_frame;
}

void draw_popovers(ImDrawList* dl)
{
    if (g_layer.frame != ImGui::GetFrameCount())
        return;
    g_layer.frame = -1;

    ImDrawList& list = g_layer.list;
    for (const ImDrawCmd& cmd : list.CmdBuffer)
    {
        if (cmd.ElemCount == 0)
            continue;
        dl->PushClipRect(ImVec2(cmd.ClipRect.x, cmd.ClipRect.y),
                         ImVec2(cmd.ClipRect.z, cmd.ClipRect.w));
        dl->PushTexture(cmd.TexRef);
        for (unsigned int first = 0; first < cmd.ElemCount; first += k_batch)
        {
            const unsigned int count = ImMin(k_batch, cmd.ElemCount - first);
            dl->PrimReserve(static_cast<int>(count), static_cast<int>(count));
            for (unsigned int i = first; i < first + count; i++)
            {
                const ImDrawVert& v = list.VtxBuffer[static_cast<int>(
                    cmd.VtxOffset + list.IdxBuffer[static_cast<int>(cmd.IdxOffset + i)])];
                dl->PrimWriteIdx(static_cast<ImDrawIdx>(dl->_VtxCurrentIdx));
                dl->PrimWriteVtx(v.pos, v.uv, v.col);
            }
        }
        dl->PopTexture();
        dl->PopClipRect();
    }
    list._SetDrawListSharedData(nullptr);
}
}
