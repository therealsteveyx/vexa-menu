#pragma once

#include <d3d11.h>
#include <wrl/client.h>

namespace vexa::graphics
{
Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> create_rgba_texture(
    ID3D11Device* device, ID3D11DeviceContext* context, const unsigned char* pixels,
    unsigned int width, unsigned int height, bool generate_mips = true);
}
