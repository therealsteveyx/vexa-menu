#include "graphics/texture.h"

#include <climits>

namespace vexa::graphics
{
using Microsoft::WRL::ComPtr;

ComPtr<ID3D11ShaderResourceView> create_rgba_texture(ID3D11Device* device,
                                                     ID3D11DeviceContext* context,
                                                     const unsigned char* pixels,
                                                     unsigned int width, unsigned int height,
                                                     bool generate_mips)
{
    ComPtr<ID3D11ShaderResourceView> view;
    if (!device || !context || !pixels || width == 0 || height == 0)
        return view;

    D3D11_TEXTURE2D_DESC description{};
    description.Width = width;
    description.Height = height;
    description.MipLevels = generate_mips ? 0u : 1u;
    description.ArraySize = 1;
    description.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    description.SampleDesc.Count = 1;
    description.Usage = D3D11_USAGE_DEFAULT;
    description.BindFlags =
        D3D11_BIND_SHADER_RESOURCE | (generate_mips ? D3D11_BIND_RENDER_TARGET : 0u);
    description.MiscFlags = generate_mips ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0u;

    ComPtr<ID3D11Texture2D> texture;
    if (FAILED(device->CreateTexture2D(&description, nullptr, &texture)))
        return view;

    context->UpdateSubresource(texture.Get(), 0, nullptr, pixels, width * 4u, 0);

    D3D11_SHADER_RESOURCE_VIEW_DESC view_description{};
    view_description.Format = description.Format;
    view_description.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    view_description.Texture2D.MipLevels = generate_mips ? UINT_MAX : 1u;
    if (FAILED(device->CreateShaderResourceView(texture.Get(), &view_description, &view)))
        return {};

    if (generate_mips)
        context->GenerateMips(view.Get());
    return view;
}
}
