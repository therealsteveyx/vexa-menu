#include "ui/typography/font_cache.h"

#include "ui/runtime.h"
#include "ui/typography/kerning.h"
#include "ui/typography/sfnt_reader.h"

#include <cmath>
#include <utility>

namespace vexa
{
namespace
{
float em_scale(const std::vector<unsigned char>& blob)
{
    const sfnt_reader reader(blob);
    const std::size_t head = reader.table("head");
    const std::size_t hhea = reader.table("hhea");
    if (head == 0 || hhea == 0)
        return 1.f;

    const float units_per_em = static_cast<float>(reader.u16(head + 18));
    const float ascent = static_cast<float>(reader.s16(hhea + 4));
    const float descent = static_cast<float>(reader.s16(hhea + 6));
    if (units_per_em <= 0.f || ascent - descent <= 0.f)
        return 1.f;
    return (ascent - descent) / units_per_em;
}

float kerning_hook(ImFont* font, float size, unsigned int previous, unsigned int current, void*)
{
    const std::vector<unsigned char>* source = fonts.source_of(font);
    if (!source)
        return 0.f;

    const kerning::data& data = kerning::get(*source);
    const float value = kerning::pair(data, previous, current) * size / kerning::layout_units(data);
    return std::floor(value + 0.5f);
}

ImFont* add_to_atlas(const std::vector<unsigned char>& family, float pixels, bool merge)
{
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    config.MergeMode = merge;
    return ImGui::GetIO().Fonts->AddFontFromMemoryTTF(const_cast<unsigned char*>(family.data()),
                                                      static_cast<int>(family.size()), pixels,
                                                      &config);
}
}

void font_cache::update()
{
    if (!ui_runtime::fonts_dirty)
        return;

    ImGui::GetIO().Fonts->Clear();
    for (const entry& previous : std::exchange(entries_, {}))
        add(*previous.source, previous.size);
    ui_runtime::fonts_dirty = false;
}

ImFont* font_cache::get(const std::vector<unsigned char>& family, float size)
{
    for (const entry& cached : entries_)
        if (cached.source == &family && cached.size == size)
            return cached.font;
    return add(family, size);
}

const std::vector<unsigned char>* font_cache::source_of(const ImFont* font) const
{
    for (const entry& cached : entries_)
        if (cached.font == font)
            return cached.source;
    return nullptr;
}

void font_cache::install_kerning()
{
    ImGui::GetIO().Fonts->KerningFunc = kerning_hook;
}

void font_cache::add_fallback(const std::vector<unsigned char>& family, float scale)
{
    fallbacks_.push_back({&family, scale});
}

ImFont* font_cache::add(const std::vector<unsigned char>& family, float size)
{
    const float pixels = std::floor(size * em_scale(family) * ui_runtime::scale + 0.5f);
    ImFont* font = add_to_atlas(family, pixels, false);
    for (const fallback& extra : fallbacks_)
        add_to_atlas(*extra.source, std::floor(pixels * extra.scale + 0.5f), true);

    entries_.push_back({&family, size, font});
    return font;
}
}
