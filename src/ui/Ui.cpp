#include "Ui.h"
#include "Panels.h"
#include "Theme.h"
#include "Widgets.h"
#include "imgui.h"
#include "imgui_internal.h"   // DockBuilder
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>
#include <algorithm>


// To add a panel: write its function in a new file, declare it in Panels.h, add one line here.
// The name must be the same as in its ImGui::Begin("...").
enum class Dock { Hidden, RightTop, RightBottom, BottomLeft, BottomRight };

struct Panel
{
    const char* name;
    void      (*show)(AppState& app, bool* open);
    Dock        layout;     // where it sits in the Layout workspace
    Dock        styling;    // where it sits in the Styling workspace
    bool        open;
};

static Panel g_Panels[] = {
    { "Outliner",     ShowOutliner,    Dock::RightTop,    Dock::Hidden,      true  },
    { "Properties",   ShowProperties,  Dock::RightBottom, Dock::RightBottom, true  },
    { "Style Editor", ShowStyleEditor, Dock::Hidden,      Dock::RightTop,    false },
    { "Timeline",     ShowTimeline,    Dock::BottomLeft,  Dock::BottomLeft,  true  },
    { "My Panel",     ShowMyPanel,     Dock::BottomRight, Dock::BottomRight, true  },
};

// Sizes of the areas, as a part of the window 
static const float kRightWidth[]     = { 0.24f, 0.27f };   // Layout, Styling
static const float kRightTopHeight[] = { 0.30f, 0.56f };
static const float kBottomHeight     = 0.30f;
static const float kMyPanelWidth     = 0.42f;              // part of the bottom area

static const char* kDockNames[] = { "DockLayout", "DockStyling" };
static float       g_Dpi = 1.0f;

static Dock PlaceOf(const Panel& p, Workspace w) { return w == Workspace::Layout ? p.layout : p.styling; }

static void BuildLayout(ImGuiID root, Workspace workspace, ImVec2 size)
{
    ImGui::DockBuilderRemoveNode(root);
    ImGui::DockBuilderAddNode(root, ImGuiDockNodeFlags_DockSpace);
    ImGui::DockBuilderSetNodeSize(root, size);

    // Cut a piece off one side; what is left stays in `center`, where the triangle is
    ImGuiID center = root, right, rightTop, rightBottom, bottom, bottomLeft, bottomRight;
    right       = ImGui::DockBuilderSplitNode(center, ImGuiDir_Right, kRightWidth[(int)workspace], nullptr, &center);
    bottom      = ImGui::DockBuilderSplitNode(center, ImGuiDir_Down, kBottomHeight, nullptr, &center);
    rightTop    = ImGui::DockBuilderSplitNode(right, ImGuiDir_Up, kRightTopHeight[(int)workspace], nullptr, &rightBottom);
    bottomRight = ImGui::DockBuilderSplitNode(bottom, ImGuiDir_Right, kMyPanelWidth, nullptr, &bottomLeft);

    for (Panel& p : g_Panels) {
        const Dock place = PlaceOf(p, workspace);
        p.open = place != Dock::Hidden;
        const ImGuiID id = place == Dock::RightTop    ? rightTop
                         : place == Dock::RightBottom ? rightBottom
                         : place == Dock::BottomLeft  ? bottomLeft
                         : place == Dock::BottomRight ? bottomRight : 0;
        if (id) ImGui::DockBuilderDockWindow(p.name, id);
    }
    // Tabs have their own close button, so drop the second one at the end of each tab bar
    for (ImGuiID id : { rightTop, rightBottom, bottomLeft, bottomRight })
        if (ImGuiDockNode* node = ImGui::DockBuilderGetNode(id))
            node->SetLocalFlags(node->LocalFlags | ImGuiDockNodeFlags_NoCloseButton);
    ImGui::DockBuilderFinish(root);
}

// The area between the top bar and the status bar. Panels stick to its sides, the triangle gets the rest.
static void ShowDockArea(AppState& app)
{
    const ImGuiViewport* window = ImGui::GetMainViewport();
    const ImVec2 size(window->WorkSize.x, window->WorkSize.y - TopBarHeight() - StatusBarHeight());
    ImGui::SetNextWindowPos(ImVec2(window->WorkPos.x, window->WorkPos.y + TopBarHeight()));
    ImGui::SetNextWindowSize(size);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::Begin("##DockArea", nullptr,
        ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoBackground);
    ImGui::PopStyleVar(2);

    // Only the dock area of the current workspace exists, so ui_layout.ini also remembers which one was open
    static bool      firstFrame = true;
    static Workspace shown      = app.workspace;
    if (firstFrame) {
        firstFrame = false;
        for (int i = 0; i < 2; ++i)
            if (ImGui::DockBuilderGetNode(ImGui::GetID(kDockNames[i]))) app.workspace = (Workspace)i;
        shown = app.workspace;
        for (Panel& p : g_Panels) p.open = PlaceOf(p, shown) != Dock::Hidden;
    }
    if (app.workspace != shown) {
        ImGui::DockBuilderRemoveNode(ImGui::GetID(kDockNames[(int)shown]));
        shown           = app.workspace;
        app.resetLayout = true;
    }
    const ImGuiID id = ImGui::GetID(kDockNames[(int)app.workspace]);
    if (app.resetLayout || !ImGui::DockBuilderGetNode(id)) BuildLayout(id, app.workspace, size);
    app.resetLayout = false;

    ImGui::DockSpace(id, ImVec2(0.0f, 0.0f),
                     ImGuiDockNodeFlags_PassthruCentralNode | ImGuiDockNodeFlags_NoDockingOverCentralNode);
    if (const ImGuiDockNode* node = ImGui::DockBuilderGetCentralNode(id)) {
        app.viewport.x = node->Pos.x - window->Pos.x;
        app.viewport.y = node->Pos.y - window->Pos.y;
        app.viewport.w = std::max(node->Size.x, 1.0f);
        app.viewport.h = std::max(node->Size.y, 1.0f);
    }
    ImGui::End();
}

void PanelMenuItems()
{
    for (Panel& p : g_Panels) ImGui::MenuItem(p.name, nullptr, &p.open);
}

void Ui::Init(GLFWwindow* window)
{
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigWindowsMoveFromTitleBarOnly = true;
    io.IniFilename = "ui_layout.ini";       // remembers where the panels are. Delete it to start fresh.

#ifndef __APPLE__
    float scaleY = 1.0f;
    glfwGetWindowContentScale(window, &g_Dpi, &scaleY);
    g_Dpi = std::clamp(g_Dpi, 1.0f, 3.0f);
#endif
    Theme::LoadFont();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

void Ui::Build(AppState& app)
{
    Theme::Apply(app.style, g_Dpi);         // every frame, so the Style Editor works live
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    Widgets::showFileNames = app.showFileNames;
    ShowTopBar(app);
    ShowStatusBar(app);
    ShowDockArea(app);
    ShowViewport(app);
    for (Panel& p : g_Panels)
        if (p.open) p.show(app, &p.open);
    if (app.showImGuiDemo) ImGui::ShowDemoWindow(&app.showImGuiDemo);

    ImGui::Render();
}

void Ui::Render()
{
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void Ui::Shutdown()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}
