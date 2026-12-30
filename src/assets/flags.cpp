#define _CRT_SECURE_NO_WARNINGS

#include "assets/flags.h"

#include "assets/flag_data.h"
#include "graphics/texture.h"

#include "imgui_internal.h"

#include <windows.h>

#include <cmath>
#include <string>
#include <vector>

#pragma warning(push, 0)
#define NANOSVG_IMPLEMENTATION
#include "nanosvg/nanosvg.h"
#define NANOSVGRAST_IMPLEMENTATION
#include "nanosvg/nanosvgrast.h"
#pragma warning(pop)

namespace vexa::flags
{
namespace
{
constexpr float k_aspect = 4.f / 3.f;

struct sized_texture
{
    int width = 0;
    int height = 0;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> srv;
};

struct flag
{
    NSVGimage* image = nullptr;
    std::vector<sized_texture> textures;
};

flag g_flags[i18n::k_language_count];
ID3D11Device* g_device = nullptr;
ID3D11DeviceContext* g_context = nullptr;
NSVGrasterizer* g_rasterizer = nullptr;

ID3D11ShaderResourceView* texture(flag& f, int width, int height)
{
    for (const sized_texture& t : f.textures)
        if (t.width == width && t.height == height)
            return t.srv.Get();

    if (!f.image || !g_rasterizer || f.image->width <= 0.f || f.image->height <= 0.f)
        return nullptr;

    std::vector<unsigned char> pixels(static_cast<size_t>(width) * static_cast<size_t>(height) *
                                      4u);
    const float scale = ImMax(static_cast<float>(width) / f.image->width,
                              static_cast<float>(height) / f.image->height);
    nsvgRasterize(g_rasterizer, f.image, 0.f, 0.f, scale, pixels.data(), width, height, width * 4);

    sized_texture t;
    t.width = width;
    t.height = height;
    t.srv = graphics::create_rgba_texture(g_device, g_context, pixels.data(),
                                          static_cast<unsigned int>(width),
                                          static_cast<unsigned int>(height), false);
    f.textures.push_back(t);
    return f.textures.back().srv.Get();
}
}

void init(ID3D11Device* device, ID3D11DeviceContext* context)
{
    g_device = device;
    g_context = context;
    if (!g_rasterizer)
        g_rasterizer = nsvgCreateRasterizer();

    for (int i = 0; i < i18n::k_language_count; i++)
    {
        if (g_flags[i].image)
            continue;
        std::string svg(k_svg[i]);
        g_flags[i].image = nsvgParse(svg.data(), "px", 96.f);
    }
}

void shutdown()
{
    for (flag& f : g_flags)
    {
        f.textures.clear();
        if (f.image)
        {
            nsvgDelete(f.image);
            f.image = nullptr;
        }
    }
    if (g_rasterizer)
    {
        nsvgDeleteRasterizer(g_rasterizer);
        g_rasterizer = nullptr;
    }
    g_device = nullptr;
    g_context = nullptr;
}

ImVec2 size(float height)
{
    return ImVec2(static_cast<float>(std::lround(height * k_aspect)),
                  static_cast<float>(std::lround(height)));
}

void draw(ImDrawList* dl, i18n::language which, const ImVec2& top_left, float height, float alpha,
          float rounding)
{
    if (!dl || alpha <= 0.004f)
        return;
    const ImVec2 extent = size(height);
    if (extent.x < 1.f || extent.y < 1.f)
        return;

    ID3D11ShaderResourceView* srv = texture(g_flags[static_cast<int>(which)],
                                            static_cast<int>(extent.x), static_cast<int>(extent.y));
    if (!srv)
        return;

    const int a = static_cast<int>(ImClamp(alpha, 0.f, 1.f) * 255.f + 0.5f);
    dl->AddImageRounded(reinterpret_cast<ImTextureID>(srv), top_left, top_left + extent,
                        ImVec2(0.f, 0.f), ImVec2(1.f, 1.f), IM_COL32(255, 255, 255, a), rounding);
}
}
