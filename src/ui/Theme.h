#pragma once
#include "AppState.h"
#include "imgui.h"

namespace Theme
{
    void LoadFont();                                 // once, at the start
    void Apply(const UiStyle& style, float dpi);     // UiStyle -> all of ImGui's colors and sizes

    // Colors for things the panels draw themselves. They follow the Style Editor.
    ImU32 Accent();      // selected and pressed
    ImU32 Bar();         // top bar and status bar
    ImU32 Panel();       // panel background
    ImU32 Field();       // buttons and fields
    ImU32 Text();
    ImU32 TextDim();

    constexpr ImU32 kRed    = IM_COL32(225, 95, 105, 255);
    constexpr ImU32 kGreen  = IM_COL32(140, 220, 120, 255);
    constexpr ImU32 kBlue   = IM_COL32(95, 170, 235, 255);
    constexpr ImU32 kOrange = IM_COL32(232, 141, 78, 255);
}
