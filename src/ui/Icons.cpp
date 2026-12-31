#include "Icons.h"
#include "Theme.h"
#include <algorithm>
#include <cmath>

static constexpr float kPi = 3.14159265f;

static ImVec2 Polar(ImVec2 c, float r, float degrees)
{
    const float a = degrees * kPi / 180.0f;
    return ImVec2(c.x + std::cos(a) * r, c.y + std::sin(a) * r);
}

// Coordinates go from -1 (left, top) to 1 (right, bottom)
void Icons::Draw(ImDrawList* d, Icon icon, ImVec2 c, float size, ImU32 col)
{
    const float r  = size * 0.5f;
    const float th = std::max(1.0f, size * 0.09f);
    auto P    = [&](float x, float y) { return ImVec2(c.x + x * r, c.y + y * r); };
    auto line = [&](float x0, float y0, float x1, float y1) { d->AddLine(P(x0, y0), P(x1, y1), col, th); };
    auto tri  = [&](ImVec2 a, ImVec2 b, ImVec2 e) { d->AddTriangleFilled(a, b, e, col); };

    switch (icon)
    {
        case Icon::Move:
            line(-0.65f, 0, 0.65f, 0); line(0, -0.65f, 0, 0.65f);
            tri(P(-1, 0), P(-0.6f, -0.28f), P(-0.6f, 0.28f)); tri(P(1, 0), P(0.6f, 0.28f), P(0.6f, -0.28f));
            tri(P(0, -1), P(0.28f, -0.6f), P(-0.28f, -0.6f)); tri(P(0, 1), P(-0.28f, 0.6f), P(0.28f, 0.6f));
            break;
        case Icon::Rotate:
        case Icon::Motion:
            for (float base : { 0.0f, 180.0f }) {
                d->PathArcTo(c, r * 0.72f, (base + 25.0f) * kPi / 180.0f, (base + 150.0f) * kPi / 180.0f);
                d->PathStroke(col, 0, th);
                tri(Polar(c, r * 0.42f, base + 150), Polar(c, r * 1.02f, base + 150), Polar(c, r * 0.76f, base + 185));
            }
            d->AddCircleFilled(c, r * 0.16f, col);
            break;
        case Icon::Scale:
            d->AddRect(P(-0.85f, -0.1f), P(0.1f, 0.85f), col, 0, 0, th);
            line(0.1f, -0.1f, 0.62f, -0.62f);
            tri(P(0.92f, -0.92f), P(0.88f, -0.32f), P(0.32f, -0.88f));
            break;
        case Icon::Paint:
            line(0.85f, -0.85f, 0.0f, 0.0f);
            d->AddCircleFilled(P(-0.3f, 0.3f), r * 0.42f, col);
            tri(P(-0.7f, 0.2f), P(-0.95f, 0.95f), P(-0.2f, 0.7f));
            break;
        case Icon::Triangle: {
            const ImVec2 pts[] = { P(0, 0.8f), P(-0.8f, -0.6f), P(0.8f, -0.6f) };
            d->AddPolyline(pts, 3, col, ImDrawFlags_Closed, th);
            for (const ImVec2& p : pts) d->AddCircleFilled(p, r * 0.24f, col);
            break;
        }
        case Icon::Corner: d->AddCircleFilled(c, r * 0.45f, col); break;
        case Icon::Grid:
            d->AddRect(P(-0.8f, -0.8f), P(0.8f, 0.8f), col, 0, 0, th);
            line(-0.27f, -0.8f, -0.27f, 0.8f); line(0.27f, -0.8f, 0.27f, 0.8f);
            line(-0.8f, -0.27f, 0.8f, -0.27f); line(-0.8f, 0.27f, 0.8f, 0.27f);
            break;
        case Icon::World:
        case Icon::Wireframe:
            d->AddCircle(c, r * 0.85f, col, 0, th);
            d->AddEllipse(c, ImVec2(r * 0.38f, r * 0.85f), col, 0, 0, th);
            line(-0.85f, 0, 0.85f, 0);
            break;
        case Icon::Object:
            d->AddRect(P(-0.5f, -0.5f), P(0.5f, 0.5f), col, 0, 0, th);
            for (float x : { -1.0f, 1.0f }) for (float y : { -1.0f, 1.0f }) {
                line(x * 0.9f, y * 0.9f, x * 0.9f, y * 0.5f); line(x * 0.9f, y * 0.9f, x * 0.5f, y * 0.9f);
            }
            break;
        case Icon::Material:
            d->AddCircle(c, r * 0.85f, col, 0, th);
            d->PathArcTo(c, r * 0.85f, -kPi * 0.25f, kPi * 0.75f);
            d->PathFillConvex(col);
            break;
        case Icon::Eye:
            d->AddEllipse(c, ImVec2(r * 0.95f, r * 0.58f), col, 0, 0, th);
            d->AddCircleFilled(c, r * 0.28f, col);
            break;
        case Icon::EyeClosed:
            d->AddBezierQuadratic(P(-0.9f, -0.1f), P(0, 0.85f), P(0.9f, -0.1f), col, th);
            line(-0.45f, 0.35f, -0.6f, 0.62f); line(0, 0.42f, 0, 0.75f); line(0.45f, 0.35f, 0.6f, 0.62f);
            break;
        case Icon::Play: tri(P(-0.55f, -0.8f), P(0.8f, 0), P(-0.55f, 0.8f)); break;
        case Icon::Pause:
            d->AddRectFilled(P(-0.6f, -0.75f), P(-0.15f, 0.75f), col);
            d->AddRectFilled(P(0.15f, -0.75f), P(0.6f, 0.75f), col);
            break;
        case Icon::JumpStart:
            d->AddRectFilled(P(-0.75f, -0.7f), P(-0.5f, 0.7f), col);
            tri(P(0.7f, -0.7f), P(-0.4f, 0), P(0.7f, 0.7f));
            break;
        case Icon::JumpEnd:
            d->AddRectFilled(P(0.5f, -0.7f), P(0.75f, 0.7f), col);
            tri(P(-0.7f, -0.7f), P(0.4f, 0), P(-0.7f, 0.7f));
            break;
        case Icon::ZoomIn:
        case Icon::ZoomOut:
            d->AddCircle(P(-0.2f, -0.2f), r * 0.6f, col, 0, th);
            line(0.25f, 0.25f, 0.85f, 0.85f); line(-0.5f, -0.2f, 0.1f, -0.2f);
            if (icon == Icon::ZoomIn) line(-0.2f, -0.5f, -0.2f, 0.1f);
            break;
        case Icon::Center:
            d->AddCircle(c, r * 0.5f, col, 0, th);
            d->AddCircleFilled(c, r * 0.15f, col);
            line(-1, 0, -0.5f, 0); line(0.5f, 0, 1, 0); line(0, -1, 0, -0.5f); line(0, 0.5f, 0, 1);
            break;
        case Icon::Solid: d->AddCircleFilled(c, r * 0.85f, col); break;
        case Icon::Points:
            for (ImVec2 p : { P(0, -0.65f), P(-0.7f, 0.6f), P(0.7f, 0.6f) }) d->AddCircleFilled(p, r * 0.3f, col);
            break;
    }
}

bool Icons::Button(const char* id, Icon icon, float size, bool active, const char* tooltip)
{
    const ImVec2 pos     = ImGui::GetCursorScreenPos();
    const bool   clicked = ImGui::InvisibleButton(id, ImVec2(size, size));
    const ImU32  back    = active                  ? Theme::Accent()
                         : ImGui::IsItemHovered() ? ImGui::GetColorU32(ImGuiCol_ButtonHovered) : Theme::Field();
    ImDrawList* draw = ImGui::GetWindowDrawList();
    draw->AddRectFilled(pos, ImVec2(pos.x + size, pos.y + size), back, ImGui::GetStyle().FrameRounding);
    Draw(draw, icon, ImVec2(pos.x + size * 0.5f, pos.y + size * 0.5f), size * 0.56f, Theme::Text());
    if (tooltip) ImGui::SetItemTooltip("%s", tooltip);
    return clicked;
}

void Icons::Inline(Icon icon, ImU32 color)
{
    const float  h   = ImGui::GetTextLineHeight();
    const ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::Dummy(ImVec2(h, h));
    Draw(ImGui::GetWindowDrawList(), icon, ImVec2(pos.x + h * 0.5f, pos.y + h * 0.5f), h * 0.85f, color);
}
