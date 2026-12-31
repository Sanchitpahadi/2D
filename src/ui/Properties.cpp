#include "Panels.h"
#include "Icons.h"
#include "Theme.h"
#include "Widgets.h"
#include "imgui.h"

enum class Tab { World, Object, Material, Motion };

static void ObjectTab(AppState& app)
{
    TriangleSettings& t = app.triangle;
    if (Widgets::Section("Transform")) {
        Widgets::Number("Location X", &t.x, 0.01f, -100.0f, 100.0f, "%.3f m");
        Widgets::Number("Location Y", &t.y, 0.01f, -100.0f, 100.0f, "%.3f m");
        Widgets::Number("Rotation",   &t.rotation, 0.5f, -3600.0f, 3600.0f, "%.1f\xC2\xB0");
        Widgets::Number("Scale X",    &t.scaleX, 0.01f, -100.0f, 100.0f);
        Widgets::Number("Scale Y",    &t.scaleY, 0.01f, -100.0f, 100.0f);
    }
    // Only the selected corner, or all three when the triangle is selected
    const char* names[] = { "Corner A", "Corner B", "Corner C" };
    const int   only    = (int)app.selected - (int)Selection::CornerA;
    for (int i = 0; i < 3; ++i) {
        if (only >= 0 && only < 3 && only != i) continue;
        ImGui::PushID(i);           // the three sections use the same labels, so each needs its own ID
        if (Widgets::Section(names[i])) {
            Widgets::Number("X", &t.corners[i].x, 0.01f, -100.0f, 100.0f, "%.3f m");
            Widgets::Number("Y", &t.corners[i].y, 0.01f, -100.0f, 100.0f, "%.3f m");
            Widgets::ColorField("Color", &t.corners[i].color);
        }
        ImGui::PopID();
    }
    if (Widgets::Section("Visibility")) Widgets::Check("Show", &t.visible, "In viewport");
}

static void MaterialTab(AppState& app)
{
    TriangleSettings& t = app.triangle;
    if (Widgets::Section("Fill")) {
        ImGui::PushID("fill");
        Widgets::Check("Fill", &t.fill, "Draw the surface");
        int mode = (int)t.fillMode;
        if (Widgets::Choice("Colors", &mode, "One color\0One per corner\0")) t.fillMode = (FillMode)mode;
        if (t.fillMode == FillMode::OneColor) Widgets::ColorField("Color", &t.color);
        Widgets::Slider("Opacity", &t.opacity, 0.0f, 1.0f);
        ImGui::PopID();
    }
    if (Widgets::Section("Outline")) {
        ImGui::PushID("outline");
        Widgets::Check("Outline", &t.outline, "Draw the edges");
        Widgets::ColorField("Color", &t.outlineColor);
        Widgets::Slider("Width", &t.outlineWidth, 1.0f, 40.0f, "%.1f px");
        ImGui::PopID();
    }
    if (Widgets::Section("Points")) {
        ImGui::PushID("points");
        Widgets::Check("Points", &t.points, "Draw the corners");
        Widgets::ColorField("Color", &t.pointColor);
        Widgets::Slider("Size", &t.pointSize, 2.0f, 80.0f, "%.1f px");
        ImGui::PopID();
    }
}

static void WorldTab(AppState& app)
{
    ViewSettings& v = app.view;
    if (Widgets::Section("Background")) Widgets::ColorField("Background", &v.background);
    if (Widgets::Section("Grid")) {
        Widgets::Check("Grid", &v.grid, "Show");
        Widgets::ColorField("Color", &v.gridColor);
        Widgets::Number("Step", &v.gridStep, 0.01f, 0.05f, 10.0f, "%.2f m");
    }
    if (Widgets::Section("View")) {
        Widgets::Slider("Zoom", &v.zoom, 0.05f, 20.0f, "%.2fx");
        Widgets::Number("Look at X", &v.x, 0.01f, -100.0f, 100.0f, "%.2f m");
        Widgets::Number("Look at Y", &v.y, 0.01f, -100.0f, 100.0f, "%.2f m");
    }
}

static void MotionTab(AppState& app)
{
    MotionSettings& m = app.motion;
    if (Widgets::Section("Motion")) {
        Widgets::Number("Turns", &m.turns, 0.01f, -20.0f, 20.0f, "%.2f");
        Widgets::Slider("Pulse", &m.pulse, 0.0f, 1.0f);
        Widgets::Slider("Sway",  &m.sway,  0.0f, 3.0f, "%.2f m");
    }
    ImGui::TextWrapped("Press Play in the Timeline, or drag through the frames, to see it.");
}

void ShowProperties(AppState& app, bool* open)
{
    static Tab       tab  = Tab::Object;
    static Selection last = app.selected;
    if (app.selected != last) {     // something else was clicked in the Outliner: open the tab that fits
        last = app.selected;
        tab  = (last == Selection::Grid || last == Selection::Background) ? Tab::World : Tab::Object;
    }

    if (ImGui::Begin("Properties", open))
    {
        // Icons on the left 
        const struct { Tab tab; Icon icon; const char* name; ImU32 color; } tabs[] = {
            { Tab::World,    Icon::World,    "World",    Theme::kRed    },
            { Tab::Object,   Icon::Object,   "Object",   Theme::kOrange },
            { Tab::Material, Icon::Material, "Material", Theme::kRed    },
            { Tab::Motion,   Icon::Motion,   "Motion",   Theme::kGreen  },
        };
        const float size = ImGui::GetFrameHeight() * 1.15f;
        ImGui::BeginGroup();
        for (const auto& t : tabs) {
            const ImVec2 pos = ImGui::GetCursorScreenPos();
            if (ImGui::InvisibleButton(t.name, ImVec2(size, size))) tab = t.tab;
            ImGui::SetItemTooltip("%s", t.name);
            ImDrawList* draw = ImGui::GetWindowDrawList();
            if (tab == t.tab || ImGui::IsItemHovered())
                draw->AddRectFilled(pos, ImVec2(pos.x + size, pos.y + size),
                                    ImGui::GetColorU32(tab == t.tab ? ImGuiCol_Button : ImGuiCol_Header), ImGui::GetStyle().FrameRounding);
            Icons::Draw(draw, t.icon, ImVec2(pos.x + size * 0.5f, pos.y + size * 0.5f), size * 0.55f, t.color);
        }
        ImGui::EndGroup();
        ImGui::SameLine();

        //  Fields on the right 
        ImGui::BeginChild("##content");
        switch (tab) {
            case Tab::World:    WorldTab(app);    break;
            case Tab::Object:   ObjectTab(app);   break;
            case Tab::Material: MaterialTab(app); break;
            case Tab::Motion:   MotionTab(app);   break;
        }
        ImGui::EndChild();
    }
    Widgets::FileName("Properties.cpp");
    ImGui::End();
}
