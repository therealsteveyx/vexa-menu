#pragma once

#include "imgui.h"

struct ID3D11Device;
struct ID3D11DeviceContext;

namespace vexa::logo
{
void init(ID3D11Device* device, ID3D11DeviceContext* context);
void shutdown();

float width(float height);
void draw(ImDrawList* dl, const ImVec2& top_left, float height, ImU32 tint = IM_COL32_WHITE);
}
