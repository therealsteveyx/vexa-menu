#pragma once

#include "ui/runtime.h"

#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"

#include <windows.h>

struct ID3D11Device;
struct ID3D11DeviceContext;

namespace vexa
{
class imgui_session final
{
  public:
    imgui_session() = default;
    ~imgui_session()
    {
        shutdown();
    }

    imgui_session(const imgui_session&) = delete;
    imgui_session& operator=(const imgui_session&) = delete;

    [[nodiscard]] bool initialize(HWND window, ID3D11Device* device, ID3D11DeviceContext* context)
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        context_created_ = true;

        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.IniFilename = nullptr;
        io.Fonts->TexMinWidth = 1024;
        io.Fonts->TexMinHeight = 1024;

        ImGui::StyleColorsDark();
        ImGui::GetStyle().CircleTessellationMaxError = 0.10f;

        win32_initialized_ = ImGui_ImplWin32_Init(window);
        if (!win32_initialized_)
            return false;

        dx11_initialized_ = ImGui_ImplDX11_Init(device, context);
        return dx11_initialized_;
    }

    void new_frame() const
    {
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();
    }

  private:
    void shutdown() noexcept
    {
        if (dx11_initialized_)
        {
            ImGui_ImplDX11_Shutdown();
            dx11_initialized_ = false;
        }
        if (win32_initialized_)
        {
            ImGui_ImplWin32_Shutdown();
            win32_initialized_ = false;
        }
        if (context_created_)
        {
            ui_runtime::clear_animation_states();
            ImGui::DestroyContext();
            context_created_ = false;
        }
    }

    bool context_created_ = false;
    bool win32_initialized_ = false;
    bool dx11_initialized_ = false;
};
}
