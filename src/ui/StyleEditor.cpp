#include "Panels.h"
#include "Widgets.h"
#include "imgui.h"
#include <cstdio>

struct Preset { const char* name; UiStyle style; };

//                                accent                    panel                     field                     text                      font   round  space
static const Preset kPresets[] = {
    { "Blender Dark",  UiStyle() },
    { "Light",         { { 0.36f, 0.55f, 0.85f }, { 0.78f, 0.78f, 0.78f }, { 0.90f, 0.90f, 0.90f }, { 0.08f, 0.08f, 0.08f }, 14.0f, 4.0f, 4.0f } },
    { "Midnight",      { { 0.10f, 0.55f, 0.60f }, { 0.09f, 0.12f, 0.17f }, { 0.17f, 0.22f, 0.30f }, { 0.84f, 0.90f, 0.95f }, 14.0f, 6.0f, 4.0f } },
    { "Mage",          { { 0.55f, 0.30f, 0.80f }, { 0.15f, 0.11f, 0.20f }, { 0.27f, 0.20f, 0.36f }, { 0.93f, 0.88f, 0.98f }, 15.0f, 10.0f, 5.0f } },
};

// The current look as C++, ready to paste into AppState.h
static void CopyAsCode(const UiStyle& s)
{
    char code[1024];
    std::snprintf(code, sizeof(code),
        "    Color accent   = { %.3ff, %.3ff, %.3ff };\n"
        "    Color panel    = { %.3ff, %.3ff, %.3ff };\n"
        "    Color field    = { %.3ff, %.3ff, %.3ff };\n"
        "    Color text     = { %.3ff, %.3ff, %.3ff };\n"
        "    float fontSize = %.1ff;\n"
        "    float rounding = %.1ff;\n"
        "    float spacing  = %.1ff;\n",
        s.accent.r, s.accent.g, s.accent.b, s.panel.r, s.panel.g, s.panel.b,
        s.field.r, s.field.g, s.field.b, s.text.r, s.text.g, s.text.b, s.fontSize, s.rounding, s.spacing);
    ImGui::SetClipboardText(code);
}

void ShowStyleEditor(AppState& app, bool* open)
{
    if (ImGui::Begin("Style Editor", open))
    {
        UiStyle& s = app.style;
        if (Widgets::Section("Presets")) {
            const float half = (ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x) * 0.5f;
            for (int i = 0; i < IM_ARRAYSIZE(kPresets); ++i) {
                if (i % 2) ImGui::SameLine();
                if (ImGui::Button(kPresets[i].name, ImVec2(half, 0.0f))) s = kPresets[i].style;
            }
        }
        if (Widgets::Section("Colors")) {
            Widgets::ColorField("Accent", &s.accent);
            Widgets::ColorField("Panel",  &s.panel);
            Widgets::ColorField("Field",  &s.field);
            Widgets::ColorField("Text",   &s.text);
        }
        if (Widgets::Section("Sizes")) {
            Widgets::Slider("Font",     &s.fontSize, 10.0f, 28.0f, "%.0f px");
            Widgets::Slider("Rounding", &s.rounding, 0.0f, 14.0f, "%.0f px");
            Widgets::Slider("Spacing",  &s.spacing,  1.0f, 12.0f, "%.0f px");
        }
        if (ImGui::Button("Copy as C++ Code", ImVec2(-1.0f, 0.0f))) CopyAsCode(s);
        ImGui::SetItemTooltip("Paste it into struct UiStyle in src/AppState.h, over the same lines,\nto make this the look the program starts with.");
    }
    Widgets::FileName("StyleEditor.cpp");
    ImGui::End();
}
