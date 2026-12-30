#pragma once

#include "imgui.h"

#include <vector>

namespace vexa
{
class font_cache final
{
  public:
    void update();

    ImFont* get(const std::vector<unsigned char>& family, float size);
    [[nodiscard]] const std::vector<unsigned char>* source_of(const ImFont* font) const;

    void install_kerning();
    void add_fallback(const std::vector<unsigned char>& family, float scale);

  private:
    struct entry
    {
        const std::vector<unsigned char>* source;
        float size;
        ImFont* font;
    };

    struct fallback
    {
        const std::vector<unsigned char>* source;
        float scale;
    };

    ImFont* add(const std::vector<unsigned char>& family, float size);

    std::vector<entry> entries_;
    std::vector<fallback> fallbacks_;
};

inline font_cache fonts;
}
