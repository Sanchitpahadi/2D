#pragma once
#include "imgui.h"

// Icons are drawn with lines, so they stay sharp at any size and need no image files
enum class Icon
{
    Move, Rotate, Scale, Paint,
    Triangle, Corner, Grid, World, Object, Material, Motion,
    Eye, EyeClosed,
    Play, Pause, JumpStart, JumpEnd,
    ZoomIn, ZoomOut, Center,
    Wireframe, Solid, Points
};

namespace Icons
{
    void Draw(ImDrawList* draw, Icon icon, ImVec2 center, float size, ImU32 color);

    // Square button.  paints it in the accent color .
    bool Button(const char* id, Icon icon, float size, bool active = false, const char* tooltip = nullptr);

    // One text line high, placed next to text
    void Inline(Icon icon, ImU32 color);
}
