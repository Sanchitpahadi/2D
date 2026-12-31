
#include "Panels.h"
#include "Theme.h"
#include "Widgets.h"
#include "imgui.h"
#include <cstdlib>

static float Random(float min, float max) { return min + (max - min) * (std::rand() / (float)RAND_MAX); }

void ShowMyPanel(AppState& app, bool* open)
{
    TriangleSettings& t = app.triangle;             // short name for app.triangle

    if (ImGui::Begin("My Panel", open))
    {
        ImGui::TextDisabled("Edit src/ui/MyPanel.cpp to change this panel");

        ImGui::SliderFloat("Rotation", &t.rotation, -180.0f, 180.0f, "%.0f deg");

        float size = t.scaleX;
        if (ImGui::SliderFloat("Size", &size, 0.1f, 3.0f)) t.scaleX = t.scaleY = size;

        
        if (ImGui::Button("Random Colors")) {
            t.fillMode = FillMode::CornerColors;
            for (Corner& c : t.corners) c.color = { Random(0, 1), Random(0, 1), Random(0, 1) };
        }
        ImGui::SameLine();                          // the next widget stays on this line
        if (ImGui::Button("Reset")) t = TriangleSettings();

        // 5. A checkbox
        ImGui::SameLine();
        ImGui::Checkbox("Outline", &t.outline);

        // 6. Something that only shows when it is needed
        if (t.outline) ImGui::SliderFloat("Outline Width", &t.outlineWidth, 1.0f, 40.0f, "%.0f px");

        // 7. Add yours here:

    }
    Widgets::FileName("MyPanel.cpp");
    ImGui::End();
}
