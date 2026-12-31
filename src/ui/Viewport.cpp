#include "Panels.h"
#include "Icons.h"
#include "Theme.h"
#include "Widgets.h"
#include "imgui.h"
#include <algorithm>
#include <cstdio>

static constexpr ImGuiWindowFlags kOverlay =
    ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
    ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBringToFrontOnFocus |
    ImGuiWindowFlags_NoNav;

static float HeaderHeight() { return ImGui::GetFrameHeight() + 8.0f; }

static void SetShape(TriangleSettings& t, float ax, float ay, float bx, float by, float cx, float cy)
{
    t.corners[0].x = ax; t.corners[0].y = ay;
    t.corners[1].x = bx; t.corners[1].y = by;
    t.corners[2].x = cx; t.corners[2].y = cy;
}

// A flat button that opens a list
template <typename Items>
static void Menu(const char* name, Items items)
{
    ImGui::PushStyleColor(ImGuiCol_Button, IM_COL32(0, 0, 0, 0));
    if (ImGui::Button(name)) ImGui::OpenPopup(name);
    ImGui::PopStyleColor();
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetItemRectMin().x, ImGui::GetItemRectMax().y + 2.0f));
    if (ImGui::BeginPopup(name)) { items(); ImGui::EndPopup(); }
    ImGui::SameLine(0.0f, 0.0f);
}

// The fields in the header belong to the tool that is active in the tool shelf
static void ToolSettings(AppState& app)
{
    TriangleSettings& t = app.triangle;
    const float width = ImGui::GetFontSize() * 6.0f;
    auto field = [&](const char* id, float* value, float speed, float min, float max, const char* format) {
        ImGui::SetNextItemWidth(width);
        ImGui::DragFloat(id, value, speed, min, max, format, ImGuiSliderFlags_AlwaysClamp);
        ImGui::SameLine(0.0f, 2.0f);
    };
    switch (app.tool) {
        case Tool::Move:
            field("##moveX", &t.x, 0.01f, -100.0f, 100.0f, "X  %.2f");
            field("##moveY", &t.y, 0.01f, -100.0f, 100.0f, "Y  %.2f");
            break;
        case Tool::Rotate:
            field("##angle", &t.rotation, 0.5f, -3600.0f, 3600.0f, "Angle  %.1f\xC2\xB0");
            break;
        case Tool::Scale:
            field("##scaleX", &t.scaleX, 0.01f, -100.0f, 100.0f, "X  %.2f");
            field("##scaleY", &t.scaleY, 0.01f, -100.0f, 100.0f, "Y  %.2f");
            break;
        case Tool::Paint:
            if (t.fillMode == FillMode::OneColor) {
                ImGui::ColorEdit3("##paint", &t.color.r, ImGuiColorEditFlags_NoInputs);
                ImGui::SameLine(0.0f, 2.0f);
            } else {
                for (int i = 0; i < 3; ++i) {
                    ImGui::PushID(i);
                    ImGui::ColorEdit3("##paint", &t.corners[i].color.r, ImGuiColorEditFlags_NoInputs);
                    ImGui::PopID();
                    ImGui::SameLine(0.0f, 2.0f);
                }
            }
            break;
    }
}

static void Header(AppState& app)
{
    TriangleSettings& t = app.triangle;
    ImGui::SetNextWindowPos(ImVec2(app.viewport.x, app.viewport.y));
    ImGui::SetNextWindowSize(ImVec2(app.viewport.w, HeaderHeight()));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 4.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1.0f, 1.0f));
    ImGui::Begin("##ViewportHeader", nullptr, kOverlay);
    ImGui::PopStyleVar(3);

    Menu("View", [&] {
        ImGui::MenuItem("Grid", nullptr, &app.view.grid);
        ImGui::MenuItem("Tool Shelf", nullptr, &app.showToolShelf);
        ImGui::Separator();
        if (ImGui::MenuItem("Center")) { app.view.x = app.view.y = 0.0f; app.view.zoom = 1.0f; }
    });
    Menu("Triangle", [&] {
        if (ImGui::BeginMenu("Shape")) {
            if (ImGui::MenuItem("Standard"))     SetShape(t, 0.0f, 1.0f, -1.0f, -0.75f, 1.0f, -0.75f);
            if (ImGui::MenuItem("Equilateral"))  SetShape(t, 0.0f, 1.0f, -0.866f, -0.5f, 0.866f, -0.5f);
            if (ImGui::MenuItem("Right Angled")) SetShape(t, -0.8f, 0.8f, -0.8f, -0.8f, 0.8f, -0.8f);
            if (ImGui::MenuItem("Arrow"))        SetShape(t, 1.2f, 0.0f, -0.8f, 0.5f, -0.8f, -0.5f);
            ImGui::EndMenu();
        }
        if (ImGui::MenuItem("Flip X")) t.scaleX = -t.scaleX;
        if (ImGui::MenuItem("Flip Y")) t.scaleY = -t.scaleY;
        ImGui::Separator();
        if (ImGui::MenuItem("Clear Location")) t.x = t.y = 0.0f;
        if (ImGui::MenuItem("Clear Rotation")) t.rotation = 0.0f;
        if (ImGui::MenuItem("Clear Scale"))    t.scaleX = t.scaleY = 1.0f;
    });
    ImGui::SameLine(0.0f, ImGui::GetFontSize());
    ToolSettings(app);

    // Right side: what is drawn. The three can be on at the same time.
    const float size = ImGui::GetFrameHeight();
    ImGui::SameLine(std::max(ImGui::GetCursorPosX() + 8.0f, app.viewport.w - size * 3.0f - 12.0f));
    if (Icons::Button("##outline", Icon::Wireframe, size, t.outline, "Outline")) t.outline = !t.outline;
    ImGui::SameLine(0.0f, 2.0f);
    if (Icons::Button("##points", Icon::Points, size, t.points, "Points")) t.points = !t.points;
    ImGui::SameLine(0.0f, 2.0f);
    if (Icons::Button("##fill", Icon::Solid, size, t.fill, "Fill")) t.fill = !t.fill;

    Widgets::FileName("Viewport.cpp");
    ImGui::End();
}

static void ToolShelf(AppState& app)
{
    const float size = ImGui::GetFrameHeight() * 1.45f;
    ImGui::SetNextWindowPos(ImVec2(app.viewport.x + 6.0f, app.viewport.y + HeaderHeight() + 6.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 2.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1.0f, 1.0f));
    ImGui::Begin("##ToolShelf", nullptr, kOverlay | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_AlwaysAutoResize);
    const struct { Tool tool; Icon icon; const char* name; } tools[] = {
        { Tool::Move,   Icon::Move,   "Move"   },
        { Tool::Rotate, Icon::Rotate, "Rotate" },
        { Tool::Scale,  Icon::Scale,  "Scale"  },
        { Tool::Paint,  Icon::Paint,  "Colors" },
    };
    for (const auto& t : tools)
        if (Icons::Button(t.name, t.icon, size, app.tool == t.tool, t.name)) app.tool = t.tool;
    ImGui::End();
    ImGui::PopStyleVar(3);
}

static void ZoomButtons(AppState& app)
{
    ViewSettings& v = app.view;
    const float size = ImGui::GetFrameHeight() * 1.2f;
    ImGui::SetNextWindowPos(ImVec2(app.viewport.x + app.viewport.w - size - 10.0f, app.viewport.y + HeaderHeight() + 8.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1.0f, 1.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, size * 0.5f);   // round buttons
    ImGui::Begin("##ZoomButtons", nullptr, kOverlay | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_AlwaysAutoResize);
    if (Icons::Button("##in",  Icon::ZoomIn,  size, false, "Zoom in"))  v.zoom = std::min(v.zoom * 1.25f, 20.0f);
    if (Icons::Button("##out", Icon::ZoomOut, size, false, "Zoom out")) v.zoom = std::max(v.zoom / 1.25f, 0.05f);
    if (Icons::Button("##center", Icon::Center, size, false, "Center")) { v.x = v.y = 0.0f; v.zoom = 1.0f; }
    ImGui::End();
    ImGui::PopStyleVar(3);
}

void ShowViewport(AppState& app)
{
    if (app.viewport.w < 50.0f || app.viewport.h < 50.0f) return;
    Header(app);
    if (app.showToolShelf) ToolShelf(app);
    ZoomButtons(app);

    // Text straight on the background, like the view name in Blender
    static const char* names[] = { "Triangle", "Corner A", "Corner B", "Corner C", "Grid", "Background" };
    char text[64];
    std::snprintf(text, sizeof(text), "Front Orthographic\n(%.0f) Scene | %s", app.motion.frame, names[(int)app.selected]);
    const float left = app.showToolShelf ? ImGui::GetFrameHeight() * 1.45f + 18.0f : 12.0f;
    const ImVec2 pos(app.viewport.x + left, app.viewport.y + HeaderHeight() + 8.0f);
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    draw->AddText(ImVec2(pos.x + 1.0f, pos.y + 1.0f), IM_COL32(0, 0, 0, 170), text);
    draw->AddText(pos, IM_COL32(235, 235, 235, 255), text);
}
