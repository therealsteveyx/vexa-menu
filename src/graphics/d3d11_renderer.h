#pragma once

#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>

#include <array>

namespace vexa::graphics
{
class d3d11_renderer final
{
  public:
    d3d11_renderer() = default;
    ~d3d11_renderer();

    d3d11_renderer(const d3d11_renderer&) = delete;
    d3d11_renderer& operator=(const d3d11_renderer&) = delete;

    [[nodiscard]] bool initialize(HWND window);
    [[nodiscard]] bool resize(UINT width, UINT height);

    [[nodiscard]] HRESULT test_occlusion();
    void clear(const std::array<float, 4>& color) const;
    [[nodiscard]] HRESULT present(UINT sync_interval = 1);

    [[nodiscard]] ID3D11Device* device() const noexcept;
    [[nodiscard]] ID3D11DeviceContext* context() const noexcept;

  private:
    [[nodiscard]] bool create_render_target();
    void limit_frame_latency() const;
    void reset() noexcept;

    Microsoft::WRL::ComPtr<ID3D11Device> device_;
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> context_;
    Microsoft::WRL::ComPtr<IDXGISwapChain> swap_chain_;
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> render_target_;
    bool occluded_ = false;
};
}
