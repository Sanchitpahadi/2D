#include "Widgets.h"
#include "Theme.h"
#include <algorithm>
#include <string>

bool Widgets::showFileNames = false;

static constexpr float kLabelWidth = 0.38f;   // part of the row used by the label

// "##" hides the text and keeps it as the widget's ID
static std::string Hidden(const char* label) { return std::string("##") + label; }

bool Widgets::Section(const char* title)
{
    return ImGui::CollapsingHeader(title, ImGuiTreeNodeFlags_DefaultOpen);
}

void Widgets::Label(const char* text)
{
    const float left = ImGui::GetContentRegionAvail().x * kLabelWidth;
    const float x    = ImGui::GetCursorPosX();
    ImGui::AlignTextToFramePadding();
    ImGui::SetCursorPosX(x + std::max(0.0f, left - ImGui::CalcTextSize(text).x - 6.0f));
    ImGui::TextUnformatted(text);
    ImGui::SameLine();
    ImGui::SetCursorPosX(x + left);
    ImGui::SetNextItemWidth(-1.0f);
}

bool Widgets::Number(const char* label, float* value, float speed, float min, float max, const char* format)
{
    Label(label);
    return ImGui::DragFloat(Hidden(label).c_str(), value, speed, min, max, format, ImGuiSliderFlags_AlwaysClamp);
}

bool Widgets::Whole(const char* label, int* value, int min, int max)
{
    Label(label);
    return ImGui::DragInt(Hidden(label).c_str(), value, 0.5f, min, max, "%d", ImGuiSliderFlags_AlwaysClamp);
}

bool Widgets::Slider(const char* label, float* value, float min, float max, const char* format)
{
    Label(label);
    return ImGui::SliderFloat(Hidden(label).c_str(), value, min, max, format, ImGuiSliderFlags_AlwaysClamp);
}

bool Widgets::Check(const char* label, bool* value, const char* text)
{
    Label(label);
    ImGui::PushID(label);
    const bool changed = ImGui::Checkbox(text, value);
    ImGui::PopID();
    return changed;
}

bool Widgets::Choice(const char* label, int* value, const char* items)
{
    Label(label);
    return ImGui::Combo(Hidden(label).c_str(), value, items);
}

bool Widgets::ColorField(const char* label, Color* value)
{
    Label(label);
    return ImGui::ColorEdit3(Hidden(label).c_str(), &value->r, ImGuiColorEditFlags_Float | ImGuiColorEditFlags_DisplayHex);
}

void Widgets::FileName(const char* file)
{
    if (!showFileNames) return;
    const ImVec2 pos = ImGui::GetWindowPos(), size = ImGui::GetWindowSize(), text = ImGui::CalcTextSize(file);
    // Bottom right corner; in the thin bars the middle, so the names don't cover each other
    const float  right = size.y < 60.0f ? pos.x + size.x * 0.5f : pos.x + size.x;
    const ImVec2 lo(right - text.x - 14.0f, pos.y + size.y - text.y - 8.0f);
    ImDrawList* draw = ImGui::GetForegroundDrawList();
    draw->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(255, 190, 50, 255), 0.0f, 0, 2.0f);
    draw->AddRectFilled(lo, ImVec2(right, pos.y + size.y), IM_COL32(255, 190, 50, 255));
    draw->AddText(ImVec2(lo.x + 7.0f, lo.y + 4.0f), IM_COL32(20, 20, 20, 255), file);
}
