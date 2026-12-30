#include "app/hotkeys.h"

#include <windows.h>

#include <unordered_map>

ImGuiKey ImGui_ImplWin32_KeyEventToImGuiKey(WPARAM w_param, LPARAM l_param);

namespace vexa::app
{
namespace
{
constexpr int k_virtual_key_end = 255;
constexpr int k_key_down_mask = 0x8000;

std::unordered_map<int, int> build_key_table()
{
    std::unordered_map<int, int> table;
    for (int vk = 1; vk < k_virtual_key_end; vk++)
    {
        const LPARAM scancode =
            static_cast<LPARAM>(::MapVirtualKeyW(static_cast<UINT>(vk), MAPVK_VK_TO_VSC)) << 16;
        for (const LPARAM flags : {scancode, scancode | (KF_EXTENDED << 16)})
        {
            const ImGuiKey key = ImGui_ImplWin32_KeyEventToImGuiKey(vk, flags);
            if (key != ImGuiKey_None)
                table.try_emplace(static_cast<int>(key), vk);
        }
    }
    return table;
}

int virtual_key(ImGuiKey key)
{
    switch (key)
    {
    case ImGuiKey_MouseLeft:
        return VK_LBUTTON;
    case ImGuiKey_MouseRight:
        return VK_RBUTTON;
    case ImGuiKey_MouseMiddle:
        return VK_MBUTTON;
    case ImGuiKey_MouseX1:
        return VK_XBUTTON1;
    case ImGuiKey_MouseX2:
        return VK_XBUTTON2;
    default:
        break;
    }

    static const std::unordered_map<int, int> table = build_key_table();
    const auto it = table.find(static_cast<int>(key));
    return it == table.end() ? 0 : it->second;
}
}

bool hotkey_pressed(ImGuiKey key)
{
    static std::unordered_map<int, bool> was_down;
    const int vk = virtual_key(key);
    if (vk == 0)
        return false;

    const bool down = (::GetAsyncKeyState(vk) & k_key_down_mask) != 0;
    const auto [it, first_poll] = was_down.try_emplace(static_cast<int>(key), down);
    if (first_poll)
        return false;
    const bool pressed = down && !it->second;
    it->second = down;
    return pressed;
}
}
