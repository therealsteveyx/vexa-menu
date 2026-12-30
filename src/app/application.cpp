#include "app/application.h"

#include "app/frame_pacer.h"
#include "app/hit_region.h"
#include "app/hotkeys.h"
#include "app/menu_placement.h"
#include "assets/flags.h"
#include "assets/fonts/fallback_data.h"
#include "assets/logo.h"
#include "core/product_info.h"
#include "graphics/d3d11_renderer.h"
#include "menu/data/features.h"
#include "menu/menu.h"
#include "menu/style.h"
#include "menu/widgets/keybind.h"
#include "platform/win32_window.h"
#include "ui/imgui_session.h"
#include "ui/runtime.h"
#include "ui/theme.h"
#include "ui/typography/font_cache.h"

#include "imgui.h"
#include "imgui_impl_dx11.h"
#include "imgui_impl_win32.h"
#include "imgui_internal.h"

#include <dxgi.h>

#include <optional>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND window, UINT message,
                                                             WPARAM w_param, LPARAM l_param);

namespace vexa::app
{
namespace
{
constexpr float k_cjk_scale = 1.08f;
constexpr float k_arabic_scale = 1.3f;
constexpr float k_fps_limits[] = {60.f, 120.f, 240.f, 360.f, 0.f};
constexpr DWORD k_occluded_sleep_ms = 10;
constexpr int k_exit_failure = 1;

struct texture_scope
{
    texture_scope(ID3D11Device* device, ID3D11DeviceContext* context)
    {
        flags::init(device, context);
        logo::init(device, context);
    }

    ~texture_scope()
    {
        flags::shutdown();
        logo::shutdown();
    }

    texture_scope(const texture_scope&) = delete;
    texture_scope& operator=(const texture_scope&) = delete;
};

void set_dpi(UINT dpi, bool rebuild_fonts)
{
    const UINT safe_dpi = dpi > 0 ? dpi : USER_DEFAULT_SCREEN_DPI;
    ui_runtime::set_scale(
        static_cast<float>(safe_dpi) / static_cast<float>(USER_DEFAULT_SCREEN_DPI), rebuild_fonts);
}

std::optional<LRESULT> handle_message(HWND window, UINT message, WPARAM w_param, LPARAM l_param)
{
    if (ImGui_ImplWin32_WndProcHandler(window, message, w_param, l_param))
        return static_cast<LRESULT>(true);

    if (message == WM_DPICHANGED)
        set_dpi(static_cast<UINT>(HIWORD(w_param)), true);
    return std::nullopt;
}

void load_fonts()
{
    fonts.install_kerning();
    fonts.add_fallback(noto_sans_sc, k_cjk_scale);
    fonts.add_fallback(noto_sans_arabic, k_arabic_scale);
    font_regular(text_sm);
}

bool apply_resize(platform::win32_window& window, graphics::d3d11_renderer& renderer)
{
    const std::optional<platform::client_extent> extent = window.take_pending_resize();
    if (!extent || extent->width == 0 || extent->height == 0)
        return true;
    return renderer.resize(extent->width, extent->height);
}

bool handle_hotkeys()
{
    const bool unload = hotkey_pressed(menu::features::menu.unload_key);
    const bool toggle = hotkey_pressed(menu::features::menu.menu_key);
    if (menu::keybind_listening())
        return true;
    if (unload)
        return false;
    if (toggle)
        menu::toggle_visible();
    return true;
}

float fps_limit()
{
    return k_fps_limits[ImClamp(menu::features::other.fps_limit, 0,
                                IM_ARRAYSIZE(k_fps_limits) - 1)];
}
}

int run()
{
    ImGui_ImplWin32_EnableDpiAwareness();
    const UINT initial_dpi = ::GetDpiForSystem();
    set_dpi(initial_dpi, false);

    platform::window_config config;
    config.class_name = product_info::k_window_class;
    config.title = product_info::k_window_title;
    config.logical_width = static_cast<int>(menu::style::k_width);
    config.logical_height = static_cast<int>(menu::style::k_height);

    platform::win32_window window;
    if (!window.create(config, initial_dpi, handle_message))
        return k_exit_failure;
    window.cover_work_area();

    graphics::d3d11_renderer renderer;
    if (!renderer.initialize(window.native_handle()))
        return k_exit_failure;

    window.show();

    imgui_session imgui;
    if (!imgui.initialize(window.native_handle(), renderer.device(), renderer.context()))
        return k_exit_failure;

    load_fonts();
    const texture_scope textures(renderer.device(), renderer.context());

    menu_placement placement(window.native_handle());
    hit_region region(window.native_handle());
    frame_pacer pacer;

    while (window.pump_messages())
    {
        const HRESULT visibility = renderer.test_occlusion();
        if (visibility == DXGI_STATUS_OCCLUDED)
        {
            ::Sleep(k_occluded_sleep_ms);
            continue;
        }
        if (FAILED(visibility) || !apply_resize(window, renderer))
            return k_exit_failure;

        if (!handle_hotkeys())
            break;

        fonts.update();
        imgui.new_frame();
        menu::render(placement.update());
        ui_runtime::collect_animation_states();
        placement.try_begin_drag();

        ImGui::Render();
        region.update(ImGui::GetDrawData(), placement.dragging());
        renderer.clear({0.f, 0.f, 0.f, 0.f});
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        if (FAILED(renderer.present(0)))
            return k_exit_failure;
        if (const float fps = fps_limit(); fps > 0.f)
            pacer.wait(fps);
    }
    return 0;
}
}
