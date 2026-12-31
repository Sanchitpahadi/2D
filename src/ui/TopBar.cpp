#include "Panels.h"
#include "Theme.h"
#include "Widgets.h"
#include "imgui.h"

float TopBarHeight() { return ImGui::GetFrameHeight() + 6.0f; }

static void WorkspaceTab(AppState& app, const char* name, Workspace workspace)
{
    const bool   active = app.workspace == workspace;
    const ImVec2 text   = ImGui::CalcTextSize(name);
    const ImVec2 pos    = ImGui::GetCursorScreenPos();
    const ImVec2 size(text.x + ImGui::GetFontSize() * 1.6f, ImGui::GetFrameHeight());
    if (ImGui::InvisibleButton(name, size)) app.workspace = workspace;

    ImDrawList* draw = ImGui::GetWindowDrawList();
    if (active || ImGui::IsItemHovered())
        draw->AddRectFilled(ImVec2(pos.x, pos.y + 3.0f), ImVec2(pos.x + size.x, pos.y + size.y + 4.0f),
                            active ? Theme::Panel() : ImGui::GetColorU32(ImGuiCol_Tab),
                            ImGui::GetStyle().TabRounding, ImDrawFlags_RoundCornersTop);
    draw->AddText(ImVec2(pos.x + (size.x - text.x) * 0.5f, pos.y + (size.y - text.y) * 0.5f + 1.0f),
                  active ? Theme::Text() : Theme::TextDim(), name);
    ImGui::SameLine(0.0f, 2.0f);
}

void ShowTopBar(AppState& app)
{
    const ImGuiViewport* window = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(window->WorkPos);
    ImGui::SetNextWindowSize(ImVec2(window->WorkSize.x, TopBarHeight()));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f, 0.0f));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1.0f, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_WindowBg, Theme::Bar());
    ImGui::Begin("##TopBar", nullptr,
        ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoBringToFrontOnFocus);
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(3);

    if (ImGui::BeginMenuBar())
    {
        //  Menus. Add your own items here.
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Reset Triangle")) app.triangle = TriangleSettings();
            if (ImGui::MenuItem("Reset View"))     app.view     = ViewSettings();
            if (ImGui::MenuItem("Reset Motion"))   app.motion   = MotionSettings();
            ImGui::Separator();
            if (ImGui::MenuItem("Quit")) app.quit = true;
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Window")) {
            PanelMenuItems();
            ImGui::Separator();
            ImGui::MenuItem("Tool Shelf", nullptr, &app.showToolShelf);
            if (ImGui::MenuItem("Reset Layout")) app.resetLayout = true;
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            ImGui::MenuItem("Show File Names", nullptr, &app.showFileNames);
            ImGui::SetItemTooltip("Shows which source file draws each part of the window");
            ImGui::MenuItem("All ImGui Widgets", nullptr, &app.showImGuiDemo);
            ImGui::SetItemTooltip("ImGui's own demo. find a widget you like there,\nthen look up its name in third_party/imgui/imgui_demo.cpp.");
            ImGui::EndMenu();
        }

        ImGui::Dummy(ImVec2(ImGui::GetFontSize(), 0.0f));
        WorkspaceTab(app, "Layout",  Workspace::Layout);
        WorkspaceTab(app, "Styling", Workspace::Styling);
        ImGui::EndMenuBar();
    }
    Widgets::FileName("TopBar.cpp");
    ImGui::End();
}
