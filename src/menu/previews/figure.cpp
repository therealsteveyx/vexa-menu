#include "menu/previews/figure.h"

#include "ui/motion.h"
#include "ui/svg.h"
#include "ui/theme.h"

namespace vexa::menu::figure
{
namespace
{
constexpr ImVec2 k_view_min{60.f, 24.f};
constexpr ImVec2 k_view_size{180.f, 356.f};
constexpr float k_body_tint = 0.12f;
constexpr float k_rim_tint = 0.22f;
constexpr float k_rim_alpha = 0.6f;
constexpr float k_view_mirror = 300.f;
constexpr float k_min_step = 0.25f;
constexpr ImVec2 k_light_at{150.f, 170.f};
constexpr float k_light_r = 140.f;
constexpr float k_light_alpha = 0.07f;
constexpr int k_glow_segments = 64;
constexpr ImVec2 k_floor_at{150.f, 312.f};
constexpr ImVec2 k_floor_r{50.f, 7.f};
constexpr float k_floor_alpha = 0.55f;
constexpr int k_mesh_cache = 4;

constexpr char k_half_outline[] =
    "M150 62 C160 62 166 70 166 80 C166 90 161 97 157 99 L157 104 "
    "C162 107 172 107 179 110 C186 113 189 120 189 128 L195 158 "
    "C197 168 199 185 201 200 C202 207 203 212 202 217 C201 222 197 223 196 219 "
    "C195 214 195 209 194 204 C191 190 188 175 184 162 L180 140 "
    "C179 136 178 132 177 130 C175 150 171 165 172 180 C173 190 176 198 176 206 "
    "C177 228 175 248 173 262 C173 278 174 292 173 300 L172 304 "
    "C178 306 182 309 180 312 L160 312 L160 304 "
    "C161 290 160 272 161 260 C161 242 158 222 154 210 L150 207";

const ImVector<ImVec2>& silhouette()
{
    static const ImVector<ImVec2> points = []
    {
        const ImVector<ImVec2>& half = svg::path(k_half_outline).subs[0].points;
        ImVector<ImVec2> full;
        const auto add = [&full](const ImVec2& p)
        {
            if (full.empty() || ImLengthSqr(p - full.back()) > k_min_step * k_min_step)
                full.push_back(p);
        };
        for (const ImVec2& p : half)
            add(p);
        for (int i = half.Size - 2; i > 0; i--)
            add(ImVec2(k_view_mirror - half[i].x, half[i].y));
        return full;
    }();
    return points;
}

void radial(ImDrawList* dl, const ImVec2& center, const ImVec2& radius, ImU32 inner, ImU32 outer)
{
    const ImVec2 uv = dl->_Data->TexUvWhitePixel;
    dl->PrimReserve(k_glow_segments * 3, k_glow_segments + 1);
    const auto base = static_cast<ImDrawIdx>(dl->_VtxCurrentIdx);
    dl->PrimWriteVtx(center, uv, inner);
    for (int i = 0; i < k_glow_segments; i++)
    {
        const float a = IM_PI * 2.f * static_cast<float>(i) / k_glow_segments;
        dl->PrimWriteVtx(ImVec2(center.x + ImCos(a) * radius.x, center.y + ImSin(a) * radius.y), uv,
                         outer);
    }
    for (int i = 0; i < k_glow_segments; i++)
    {
        dl->PrimWriteIdx(base);
        dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 1 + i));
        dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + 1 + (i + 1) % k_glow_segments));
    }
}

void draw_light(ImDrawList* dl, const view& v)
{
    radial(dl, v.at(k_light_at), ImVec2(k_light_r, k_light_r) * v.scale,
           motion::with_alpha(c_highlight, k_light_alpha), motion::with_alpha(c_highlight, 0.f));
    radial(dl, v.at(k_floor_at), k_floor_r * v.scale, motion::with_alpha(c_shadow, k_floor_alpha),
           motion::with_alpha(c_shadow, 0.f));
}

ImVector<ImVec2> mapped_outline(const view& v)
{
    const ImVector<ImVec2>& outline = silhouette();
    ImVector<ImVec2> mapped;
    mapped.resize(outline.Size);
    for (int i = 0; i < outline.Size; i++)
        mapped[i] = v.at(outline[i]);
    return mapped;
}

struct mesh
{
    float scale = 0.f;
    ImVector<ImDrawVert> vtx;
    ImVector<ImDrawIdx> idx;
};

const mesh& body_mesh(float scale)
{
    static mesh cache[k_mesh_cache];
    static int next = 0;
    for (const mesh& m : cache)
        if (m.scale == scale && !m.vtx.empty())
            return m;

    mesh& m = cache[next];
    next = (next + 1) % k_mesh_cache;
    ImDrawList list(ImGui::GetDrawListSharedData());
    list._ResetForNewFrame();
    list.PushClipRectFullScreen();
    const ImVector<ImVec2> outline = mapped_outline(view{ImVec2(0.f, 0.f), scale});
    list.AddConcavePolyFilled(outline.Data, outline.Size, IM_COL32_WHITE);
    m.scale = scale;
    m.vtx = list.VtxBuffer;
    m.idx = list.IdxBuffer;
    return m;
}

void fill_body(ImDrawList* dl, const view& v, ImU32 col)
{
    const mesh& m = body_mesh(v.scale);
    const ImVec2 uv = dl->_Data->TexUvWhitePixel;
    const ImU32 clear = col & ~IM_COL32_A_MASK;
    dl->PrimReserve(m.idx.Size, m.vtx.Size);
    const unsigned int base = dl->_VtxCurrentIdx;
    for (const ImDrawVert& vert : m.vtx)
        dl->PrimWriteVtx(vert.pos + v.origin, uv, (vert.col & IM_COL32_A_MASK) != 0u ? col : clear);
    for (const ImDrawIdx i : m.idx)
        dl->PrimWriteIdx(static_cast<ImDrawIdx>(base + i));
}

void draw_body(ImDrawList* dl, const view& v)
{
    const ImVector<ImVec2> mapped = mapped_outline(v);
    fill_body(dl, v, body_color());
    dl->AddPolyline(mapped.Data, mapped.Size,
                    motion::with_alpha(motion::mix(c_card, c_highlight, k_rim_tint), k_rim_alpha),
                    px(1.f), ImDrawFlags_Closed);
}
}

view fit(const ImRect& rect)
{
    const float scale = ImMin(rect.GetWidth() / k_view_size.x, rect.GetHeight() / k_view_size.y);
    return view{rect.GetCenter() - (k_view_min + k_view_size * 0.5f) * scale, scale};
}

void draw(ImDrawList* dl, const view& v)
{
    draw_light(dl, v);
    draw_body(dl, v);
}

bool contains(const ImVec2& p)
{
    const ImVector<ImVec2>& outline = silhouette();
    bool inside = false;
    for (int i = 0, j = outline.Size - 1; i < outline.Size; j = i++)
    {
        const ImVec2& a = outline[i];
        const ImVec2& b = outline[j];
        if ((a.y > p.y) != (b.y > p.y) && p.x < (b.x - a.x) * (p.y - a.y) / (b.y - a.y) + a.x)
            inside = !inside;
    }
    return inside;
}

void fill_region(ImDrawList* dl, const view& v, const ImRect& region, ImU32 col)
{
    dl->PushClipRect(v.at(region.Min), v.at(region.Max), true);
    fill_body(dl, v, col);
    dl->PopClipRect();
}

ImU32 body_color()
{
    return motion::mix(c_card, c_highlight, k_body_tint);
}
}
