#include "assets/logo.h"

#include "assets/logo_data.h"
#include "graphics/texture.h"

#pragma warning(push, 0)
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_NO_STDIO
#include "stb/stb_image.h"
#pragma warning(pop)

namespace vexa::logo
{
namespace
{
Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> g_texture;
ImVec2 g_size;
}

void init(ID3D11Device* device, ID3D11DeviceContext* context)
{
    int w = 0, h = 0, channels = 0;
    stbi_uc* pixels = stbi_load_from_memory(logo_png.data(), static_cast<int>(logo_png.size()), &w,
                                            &h, &channels, 4);
    if (!pixels)
        return;

    g_texture = graphics::create_rgba_texture(device, context, pixels, static_cast<unsigned int>(w),
                                              static_cast<unsigned int>(h));
    g_size = ImVec2(static_cast<float>(w), static_cast<float>(h));
    stbi_image_free(pixels);
}

void shutdown()
{
    g_texture.Reset();
    g_size = ImVec2(0.f, 0.f);
}

float width(float height)
{
    return g_size.y > 0.f ? height * g_size.x / g_size.y : 0.f;
}

void draw(ImDrawList* dl, const ImVec2& top_left, float height, ImU32 tint)
{
    if (!g_texture)
        return;
    dl->AddImage(reinterpret_cast<ImTextureID>(g_texture.Get()), top_left,
                 ImVec2(top_left.x + width(height), top_left.y + height), ImVec2(0.f, 0.f),
                 ImVec2(1.f, 1.f), tint);
}
}
