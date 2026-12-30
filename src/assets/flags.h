#pragma once

#include "core/language.h"

#include "imgui.h"

struct ID3D11Device;
struct ID3D11DeviceContext;

namespace vexa::flags
{
void init(ID3D11Device* device, ID3D11DeviceContext* context);
void shutdown();

ImVec2 size(float height);
void draw(ImDrawList* dl, i18n::language which, const ImVec2& top_left, float height, float alpha,
          float rounding = 0.f);
}
