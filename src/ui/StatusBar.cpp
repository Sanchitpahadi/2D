#include "Panels.h"
#include "Theme.h"
#include "Widgets.h"
#include "imgui.h"
#include <cstdio>

float StatusBarHeight() { return ImGui::GetTextLineHeight() + 8.0f; }

void ShowStatusBar(AppState& app)
{
    const ImGuiViewport* window = ImGui::GetMainViewport();
    const float h = StatusBarHeight();
    ImGui::SetNextWindowPos(ImVec2(window->WorkPos.x, window->WorkPos.y + window->WorkSize.y - h));
    ImGui::SetNextWindowSize(ImVec2(window->WorkSize.x, h));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10.0f, 4.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1.0f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, Theme::Bar());
    ImGui::Begin("##StatusBar", nullptr,
        ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoBringToFrontOnFocus);

    ImGui::TextDisabled("Drag a number to change it      Ctrl + click a number to type      Drag a tab to move a panel");

    char stats[128];
    std::snprintf(stats, sizeof(stats), "Frame %.0f   |   Zoom %.0f%%   |   %.0f FPS",
                  app.motion.frame, app.view.zoom * 100.0f, ImGui::GetIO().Framerate);
    ImGui::SameLine(ImGui::GetWindowWidth() - ImGui::CalcTextSize(stats).x - 12.0f);
    ImGui::TextDisabled("%s", stats);

    Widgets::FileName("StatusBar.cpp");
    ImGui::End();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(3);
}
