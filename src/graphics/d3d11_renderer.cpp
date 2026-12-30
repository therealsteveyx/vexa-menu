#include "graphics/d3d11_renderer.h"

#include <iterator>
#include <utility>

namespace vexa::graphics
{
using Microsoft::WRL::ComPtr;

d3d11_renderer::~d3d11_renderer()
{
    reset();
}

bool d3d11_renderer::initialize(HWND window)
{
    reset();
    if (!window)
        return false;

    DXGI_SWAP_CHAIN_DESC description{};
    description.BufferCount = 2;
    description.BufferDesc.Width = 0;
    description.BufferDesc.Height = 0;
    description.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    description.BufferDesc.RefreshRate.Numerator = 60;
    description.BufferDesc.RefreshRate.Denominator = 1;
    description.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    description.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    description.OutputWindow = window;
    description.SampleDesc.Count = 1;
    description.SampleDesc.Quality = 0;
    description.Windowed = TRUE;
    description.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    constexpr D3D_FEATURE_LEVEL k_feature_levels[] = {D3D_FEATURE_LEVEL_11_0,
                                                      D3D_FEATURE_LEVEL_10_0};

    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDXGISwapChain> swap_chain;
    D3D_FEATURE_LEVEL feature_level{};

    const auto create = [&](D3D_DRIVER_TYPE driver_type)
    {
        device.Reset();
        context.Reset();
        swap_chain.Reset();
        return ::D3D11CreateDeviceAndSwapChain(nullptr, driver_type, nullptr, 0, k_feature_levels,
                                               static_cast<UINT>(std::size(k_feature_levels)),
                                               D3D11_SDK_VERSION, &description,
                                               swap_chain.GetAddressOf(), device.GetAddressOf(),
                                               &feature_level, context.GetAddressOf());
    };

    HRESULT result = create(D3D_DRIVER_TYPE_HARDWARE);
    if (result == DXGI_ERROR_UNSUPPORTED)
        result = create(D3D_DRIVER_TYPE_WARP);
    if (FAILED(result))
        return false;

    device_ = std::move(device);
    context_ = std::move(context);
    swap_chain_ = std::move(swap_chain);
    if (!create_render_target())
    {
        reset();
        return false;
    }
    limit_frame_latency();
    return true;
}

bool d3d11_renderer::resize(UINT width, UINT height)
{
    if (!swap_chain_ || !context_ || width == 0 || height == 0)
        return false;

    context_->OMSetRenderTargets(0, nullptr, nullptr);
    render_target_.Reset();

    if (FAILED(swap_chain_->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0)))
        return false;
    return create_render_target();
}

HRESULT d3d11_renderer::test_occlusion()
{
    if (!swap_chain_)
        return E_POINTER;
    if (!occluded_)
        return S_OK;

    const HRESULT result = swap_chain_->Present(0, DXGI_PRESENT_TEST);
    if (result != DXGI_STATUS_OCCLUDED)
        occluded_ = false;
    return result;
}

void d3d11_renderer::clear(const std::array<float, 4>& color) const
{
    if (!context_ || !render_target_)
        return;

    ID3D11RenderTargetView* target = render_target_.Get();
    context_->OMSetRenderTargets(1, &target, nullptr);
    context_->ClearRenderTargetView(target, color.data());
}

HRESULT d3d11_renderer::present(UINT sync_interval)
{
    if (!swap_chain_)
        return E_POINTER;

    const HRESULT result = swap_chain_->Present(sync_interval, 0);
    occluded_ = result == DXGI_STATUS_OCCLUDED;
    return result;
}

ID3D11Device* d3d11_renderer::device() const noexcept
{
    return device_.Get();
}

ID3D11DeviceContext* d3d11_renderer::context() const noexcept
{
    return context_.Get();
}

bool d3d11_renderer::create_render_target()
{
    ComPtr<ID3D11Texture2D> back_buffer;
    if (FAILED(swap_chain_->GetBuffer(0, IID_PPV_ARGS(&back_buffer))))
        return false;
    return SUCCEEDED(device_->CreateRenderTargetView(back_buffer.Get(), nullptr, &render_target_));
}

void d3d11_renderer::limit_frame_latency() const
{
    ComPtr<IDXGIDevice1> dxgi_device;
    if (SUCCEEDED(device_.As(&dxgi_device)))
        dxgi_device->SetMaximumFrameLatency(1);
}

void d3d11_renderer::reset() noexcept
{
    if (context_)
        context_->ClearState();
    render_target_.Reset();
    swap_chain_.Reset();
    context_.Reset();
    device_.Reset();
    occluded_ = false;
}
}
