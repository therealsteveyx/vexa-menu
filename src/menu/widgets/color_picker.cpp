#include "menu/widgets/color_picker.h"

#include "menu/widgets/item.h"
#include "menu/widgets/popover.h"
#include "ui/controls/caret.h"
#include "ui/motion.h"
#include "ui/primitives.h"
#include "ui/runtime.h"
#include "ui/theme.h"

#include <cstdlib>
#include <cstring>

namespace vexa::menu
{
namespace
{
constexpr float k_chip_pad = 8.f;
constexpr float k_chip_round = 5.f;
constexpr float k_chip_dot = 7.f;
constexpr float k_chip_gap = 7.f;
constexpr float k_text_size = 12.f;
constexpr float k_panel_w = 236.f;
constexpr float k_panel_gap = 6.f;
constexpr float k_pad = 12.f;
constexpr float k_panel_round = 10.f;
constexpr float k_block_gap = 12.f;
constexpr float k_tile_gap = 6.f;
constexpr float k_tile_round = 7.f;
constexpr int k_tile_columns = 6;
constexpr float k_preview = 30.f;
constexpr float k_preview_round = 8.f;
constexpr float k_field_round = 6.f;
constexpr float k_field_pad = 10.f;
constexpr float k_field_gap = 8.f;

constexpr ImU32 k_palette[] = {
    IM_COL32(0xED, 0xED, 0xED, 0xFF),
    IM_COL32(0xB8, 0xBC, 0xC6, 0xFF),
    IM_COL32(0xD8, 0xC3, 0xA0, 0xFF),
    IM_COL32(0x9B, 0x8C, 0xE8, 0xFF),
    IM_COL32(0x8E, 0x5C, 0xD9, 0xFF),
    IM_COL32(0x63, 0x66, 0xF1, 0xFF),
    c_brand,
    IM_COL32(0x6A, 0x8D, 0xF0, 0xFF),
    IM_COL32(0x2E, 0x9A, 0xA6, 0xFF),
    IM_COL32(0x4C, 0xC3, 0xC9, 0xFF),
    IM_COL32(0x5C, 0xC9, 0xA0, 0xFF),
    IM_COL32(0x8F, 0xAE, 0x7A, 0xFF),
    IM_COL32(0xE6, 0xB5, 0x3C, 0xFF),
    IM_COL32(0xE0, 0xA0, 0x4A, 0xFF),
    IM_COL32(0xF0, 0x7A, 0x2E, 0xFF),
    IM_COL32(0xE8, 0x57, 0x2A, 0xFF),
    IM_COL32(0xD6, 0x45, 0x50, 0xFF),
    IM_COL32(0xD1, 0x7A, 0x93, 0xFF),
};
constexpr int k_palette_count = IM_ARRAYSIZE(k_palette);

constexpr float k_ring_gap = 3.f;
constexpr float k_ring = 1.5f;
constexpr float k_hash_gap = 2.f;
constexpr float k_caret_extra = 2.f;
constexpr float k_hidden = 0.01f;
constexpr int k_hex_digits = 6;
constexpr int k_hex_size = k_hex_digits + 1;
constexpr ImU32 k_rgb_mask = 0x00FFFFFFu;

struct picker
{
    ImGuiID open = 0;
    int opened_frame = -1;
    char hex[k_hex_size] = {};
    bool editing = false;
    caret cursor;
    motion::spring presence{.seeded = true};
};

struct chip_state
{
    color_tween edge;
};

struct panel_layout
{
    ImRect panel;
    ImRect palette;
    ImRect swatch;
    ImRect field;
    float rule_y;
};

picker g_picker;

void format_hex(ImU32 col, char (&out)[k_hex_size])
{
    const ImVec4 c = ImGui::ColorConvertU32ToFloat4(col);
    ImFormatString(out, k_hex_size, "%02X%02X%02X", static_cast<int>(c.x * 255.f + 0.5f),
                   static_cast<int>(c.y * 255.f + 0.5f), static_cast<int>(c.z * 255.f + 0.5f));
}

bool parse_hex(const char* text, ImU32& out)
{
    if (std::strlen(text) != k_hex_digits)
        return false;
    char* end = nullptr;
    const unsigned long value = std::strtoul(text, &end, 16);
    if (end != text + k_hex_digits)
        return false;
    out = IM_COL32((value >> 16) & 0xFF, (value >> 8) & 0xFF, value & 0xFF, 0xFF);
    return true;
}

bool same_rgb(ImU32 a, ImU32 b)
{
    return (a & k_rgb_mask) == (b & k_rgb_mask);
}

bool press(const char* id, const ImRect& rect)
{
    const ImGuiID item = claim_item(id, rect);
    bool hovered = false, held = false;
    return ImGui::ButtonBehavior(rect, item, &hovered, &held);
}

float tile_size()
{
    const float inner = px(k_panel_w) - px(k_pad) * 2.f;
    return (inner - px(k_tile_gap) * (k_tile_columns - 1)) / k_tile_columns;
}

ImRect chip_rect(const ImVec2& top_right, const char* label)
{
    const float w = px(k_chip_pad) * 2.f + px(k_chip_dot) * 2.f + px(k_chip_gap) +
                    text_width(font_medium(k_text_size), label);
    return ImRect(ImVec2(top_right.x - w, top_right.y),
                  ImVec2(top_right.x, top_right.y + px(k_color_chip_h)));
}

panel_layout layout_panel(const ImRect& chip)
{
    const float pad = px(k_pad);
    const float x = chip.Max.x - px(k_panel_w);
    const float top = chip.Max.y + px(k_panel_gap);
    const float inner = px(k_panel_w) - pad * 2.f;
    const int rows = (k_palette_count + k_tile_columns - 1) / k_tile_columns;
    const float content = tile_size() * rows + px(k_tile_gap) * (rows - 1);

    panel_layout l;
    l.palette = ImRect(ImVec2(x + pad, top + pad), ImVec2(x + pad + inner, top + pad + content));
    l.rule_y = l.palette.Max.y + px(k_block_gap);
    const ImVec2 bottom(l.palette.Min.x, l.rule_y + px(k_block_gap));
    l.swatch = ImRect(bottom, bottom + px(k_preview, k_preview));
    l.field = ImRect(ImVec2(l.swatch.Max.x + px(k_field_gap), l.swatch.Min.y),
                     ImVec2(l.palette.Max.x, l.swatch.Max.y));
    l.panel = ImRect(ImVec2(x, top), ImVec2(x + px(k_panel_w), l.swatch.Max.y + pad));
    return l;
}

void draw_chip(ImDrawList* dl, const ImRect& chip, ImU32 color, ImU32 edge, const char* label,
               bool hovered)
{
    dl->AddRectFilled(chip.Min, chip.Max, motion::mix(c_card, c_shadow, k_well), px(k_chip_round));
    dl->AddRect(chip.Min, chip.Max, edge, px(k_chip_round), px(1.f));

    const float cy = chip.GetCenter().y;
    const ImVec2 dot(chip.Min.x + px(k_chip_pad) + px(k_chip_dot), cy);
    dl->AddCircleFilled(dot, px(k_chip_dot), color);
    dl->AddCircle(dot, px(k_chip_dot), c_border_strong, 0, px(1.f));

    ImFont* f = font_medium(k_text_size);
    draw_text(dl, f,
              ImVec2(dot.x + px(k_chip_dot) + px(k_chip_gap), ImFloor(cy - f->LegacySize * 0.5f)),
              hovered ? c_foreground : c_muted_foreground, label);
}

bool palette_grid(ImDrawList* dl, const ImRect& area, ImU32* color)
{
    bool changed = false;
    const float size = tile_size();
    const float stride = size + px(k_tile_gap);
    const ImVec2 ring = px(k_ring_gap, k_ring_gap);
    for (int i = 0; i < k_palette_count; i++)
    {
        const ImVec2 at(area.Min.x + stride * (i % k_tile_columns),
                        area.Min.y + stride * (i / k_tile_columns));
        const ImRect tile(at, at + ImVec2(size, size));
        ImGui::PushID(i);
        if (press("tile", tile))
        {
            *color = k_palette[i];
            changed = true;
        }
        ImGui::PopID();

        dl->AddRectFilled(tile.Min, tile.Max, k_palette[i], px(k_tile_round));
        if (same_rgb(k_palette[i], *color))
            dl->AddRect(tile.Min - ring, tile.Max + ring, c_foreground,
                        px(k_tile_round) + px(k_ring_gap), px(k_ring));
    }
    return changed;
}

bool hex_input(const ImRect& input, ImFont* f, ImU32* color)
{
    picker& p = g_picker;
    if (!p.editing)
        format_hex(*color, p.hex);

    ui_runtime::push_font(f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding,
                        ImVec2(0.f, (input.GetHeight() - f->LegacySize) * 0.5f));
    ImGui::PushStyleColor(ImGuiCol_Text, c_foreground);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, IM_COL32_BLACK_TRANS);
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, IM_COL32_BLACK_TRANS);
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, IM_COL32_BLACK_TRANS);
    ImGui::PushStyleColor(ImGuiCol_InputTextCursor, IM_COL32_BLACK_TRANS);
    ImGui::SetCursorScreenPos(input.Min);
    ImGui::SetNextItemWidth(input.GetWidth());

    constexpr ImGuiInputTextFlags k_flags = ImGuiInputTextFlags_CharsHexadecimal |
                                            ImGuiInputTextFlags_CharsUppercase |
                                            ImGuiInputTextFlags_AutoSelectAll;
    ImU32 typed = 0;
    const bool changed =
        ImGui::InputText("##hex", p.hex, k_hex_size, k_flags) && parse_hex(p.hex, typed);
    if (changed)
        *color = typed;
    p.editing = ImGui::IsItemActive();

    ImGui::PopStyleColor(5);
    ImGui::PopStyleVar();
    ui_runtime::pop_font();
    return changed;
}

bool hex_field(ImDrawList* dl, const ImRect& field, ImU32* color)
{
    picker& p = g_picker;
    dl->AddRectFilled(field.Min, field.Max, motion::mix(c_card, c_shadow, k_well),
                      px(k_field_round));
    dl->AddRect(field.Min, field.Max, p.editing ? c_border_strong : c_border, px(k_field_round),
                px(1.f));

    ImFont* f = font_medium(k_text_size);
    draw_text(
        dl, f,
        ImVec2(field.Min.x + px(k_field_pad), ImFloor(field.GetCenter().y - f->LegacySize * 0.5f)),
        c_muted_foreground, "#");

    const ImRect input(
        ImVec2(field.Min.x + px(k_field_pad) + text_width(f, "#") + px(k_hash_gap), field.Min.y),
        ImVec2(field.Max.x - px(k_field_pad), field.Max.y));
    const bool changed = hex_input(input, f, color);
    draw_caret(dl, p.cursor, input, f->LegacySize + px(k_caret_extra), p.editing, c_foreground);
    return changed;
}

bool picker_panel(const char* id, const panel_layout& l, bool open, float t, ImU32* color)
{
    ImDrawList* dl = begin_popover();
    popover_panel(dl, l.panel, px(k_panel_round));

    ImGui::PushID(id);
    ImGui::BeginDisabled(!open);
    bool changed = palette_grid(dl, l.palette, color);
    dl->AddRectFilled(ImVec2(l.panel.Min.x + px(1.f), l.rule_y),
                      ImVec2(l.panel.Max.x - px(1.f), l.rule_y + px(1.f)), c_border);
    dl->AddRectFilled(l.swatch.Min, l.swatch.Max, *color, px(k_preview_round));
    dl->AddRect(l.swatch.Min, l.swatch.Max, c_border_strong, px(k_preview_round), px(1.f));
    changed = hex_field(dl, l.field, color) || changed;
    press("panel", l.panel);
    ImGui::EndDisabled();
    ImGui::PopID();

    end_popover(t);
    return changed;
}
}

void close_color_picker()
{
    g_picker.open = 0;
}

bool color_picker(const char* id, const ImVec2& top_right, ImU32* color)
{
    picker& p = g_picker;
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    const float dt = ImGui::GetIO().DeltaTime;
    const ImGuiID item_id = window->GetID(id);

    char label[k_hex_size + 1] = "#";
    char hex[k_hex_size];
    format_hex(*color, hex);
    ImStrncpy(label + 1, hex, k_hex_size);

    const ImRect chip = chip_rect(top_right, label);
    claim_item(id, chip);
    bool hovered = false, held = false;
    const bool pressed = ImGui::ButtonBehavior(chip, item_id, &hovered, &held);
    const ImU32 edge = ui_runtime::animation_state<chip_state>(item_id)->edge.update(
        p.open == item_id || hovered ? c_border_strong : c_border, dt, motion::k_fade);
    draw_chip(window->DrawList, chip, *color, edge, label, hovered);

    if (pressed)
    {
        p.open = p.open == item_id ? 0 : item_id;
        p.opened_frame = ImGui::GetFrameCount();
    }

    const bool open = p.open == item_id;
    const float t = ImSaturate(p.presence.to(open ? 1.f : 0.f, motion::k_spring_swap, dt));
    if (!open && (t <= k_hidden || p.open != 0))
        return false;

    const panel_layout layout = layout_panel(chip);
    const bool changed = picker_panel(id, layout, open, t, color);
    const bool escaped = ImGui::IsKeyPressed(ImGuiKey_Escape, false) && !p.editing;
    if (open && (escaped || clicked_outside(layout.panel, chip, p.opened_frame)))
        p.open = 0;
    return changed;
}
}
