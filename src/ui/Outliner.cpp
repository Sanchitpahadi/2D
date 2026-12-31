#include "Panels.h"
#include "Icons.h"
#include "Theme.h"
#include "Widgets.h"
#include "imgui.h"

// One line of the list. `visible` adds the eye; pass nullptr for things that can't be hidden.
static void Row(AppState& app, const char* name, Selection item, Icon icon, ImU32 color, int indent, bool* visible)
{
    const bool selected = app.selected == item;
    const bool hidden   = visible && !*visible;
    ImGui::PushID(name);
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    if (selected) ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0, ImGui::GetColorU32(ImGuiCol_HeaderActive, 0.7f));

    const ImVec2 start = ImGui::GetCursorPos();
    if (ImGui::Selectable("##row", false, ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowOverlap))
        app.selected = item;
    ImGui::SetCursorPos(ImVec2(start.x + indent * ImGui::GetFontSize(), start.y));
    Icons::Inline(icon, hidden ? Theme::TextDim() : color);
    ImGui::SameLine();
    if (hidden) ImGui::TextDisabled("%s", name);
    else        ImGui::TextUnformatted(name);

    ImGui::TableSetColumnIndex(1);
    if (visible) {
        const float  size = ImGui::GetTextLineHeight();
        const ImVec2 pos  = ImGui::GetCursorScreenPos();
        if (ImGui::InvisibleButton("##eye", ImVec2(size, size))) *visible = !*visible;
        Icons::Draw(ImGui::GetWindowDrawList(), hidden ? Icon::EyeClosed : Icon::Eye,
                    ImVec2(pos.x + size * 0.5f, pos.y + size * 0.5f), size * 0.85f,
                    ImGui::IsItemHovered() ? Theme::Text() : Theme::TextDim());
    }
    ImGui::PopID();
}

static ImU32 ToU32(Color c) { return ImGui::ColorConvertFloat4ToU32(ImVec4(c.r, c.g, c.b, 1.0f)); }

void ShowOutliner(AppState& app, bool* open)
{
    if (ImGui::Begin("Outliner", open) &&
        ImGui::BeginTable("##objects", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY))
    {
        ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("eye",  ImGuiTableColumnFlags_WidthFixed, ImGui::GetTextLineHeight() + 4.0f);
        const Corner* c = app.triangle.corners;
        Row(app, "Triangle",   Selection::Triangle,   Icon::Triangle, Theme::kOrange,    0, &app.triangle.visible);
        Row(app, "Corner A",   Selection::CornerA,    Icon::Corner,   ToU32(c[0].color), 1, nullptr);
        Row(app, "Corner B",   Selection::CornerB,    Icon::Corner,   ToU32(c[1].color), 1, nullptr);
        Row(app, "Corner C",   Selection::CornerC,    Icon::Corner,   ToU32(c[2].color), 1, nullptr);
        Row(app, "Grid",       Selection::Grid,       Icon::Grid,     Theme::kBlue,      0, &app.view.grid);
        Row(app, "Background", Selection::Background, Icon::World,    Theme::kRed,       0, nullptr);
        ImGui::EndTable();
    }
    Widgets::FileName("Outliner.cpp");
    ImGui::End();
}
