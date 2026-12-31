#include "Panels.h"
#include "Icons.h"
#include "Theme.h"
#include "Widgets.h"
#include "imgui.h"
#include <algorithm>
#include <cmath>
#include <cstdio>

static void Buttons(MotionSettings& m)
{
    const float size = ImGui::GetFrameHeight();
    if (Icons::Button("##first", Icon::JumpStart, size, false, "First frame")) m.frame = (float)m.first;
    ImGui::SameLine(0.0f, 2.0f);
    if (Icons::Button("##play", m.playing ? Icon::Pause : Icon::Play, size, m.playing, m.playing ? "Pause" : "Play"))
        m.playing = !m.playing;
    ImGui::SameLine(0.0f, 2.0f);
    if (Icons::Button("##last", Icon::JumpEnd, size, false, "Last frame")) m.frame = (float)m.last;

    const float width = ImGui::GetFontSize() * 5.5f;
    ImGui::SameLine(0.0f, ImGui::GetFontSize());
    ImGui::SetNextItemWidth(width);
    ImGui::DragInt("##start", &m.first, 0.5f, 0, m.last - 1, "Start  %d", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SameLine(0.0f, 2.0f);
    ImGui::SetNextItemWidth(width);
    ImGui::DragInt("##end", &m.last, 0.5f, m.first + 1, 10000, "End  %d", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SameLine(0.0f, 2.0f);
    ImGui::SetNextItemWidth(width);
    ImGui::DragFloat("##fps", &m.fps, 0.2f, 1.0f, 240.0f, "%.0f fps", ImGuiSliderFlags_AlwaysClamp);
    m.frame = std::clamp(m.frame, (float)m.first, (float)m.last);
}

// Drawn by hand: an invisible button catches the mouse, the draw list paints the lines
static void Frames(MotionSettings& m)
{
    const ImVec2 pos  = ImGui::GetCursorScreenPos();
    const ImVec2 size(std::max(ImGui::GetContentRegionAvail().x, 50.0f), std::max(ImGui::GetContentRegionAvail().y, 40.0f));
    const float  edge = ImGui::GetFontSize();
    const float  perFrame = (size.x - edge * 2.0f) / (m.last - m.first);
    auto toX = [&](float frame) { return pos.x + edge + (frame - m.first) * perFrame; };

    ImGui::InvisibleButton("##frames", size);
    if (ImGui::IsItemActive()) {
        const float frame = m.first + (ImGui::GetIO().MousePos.x - pos.x - edge) / perFrame;
        m.frame = std::clamp(std::round(frame), (float)m.first, (float)m.last);
    }

    ImDrawList* draw = ImGui::GetWindowDrawList();
    const float ruler = ImGui::GetTextLineHeight() + 8.0f;
    draw->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), ImGui::GetColorU32(ImGuiCol_Tab), ImGui::GetStyle().FrameRounding);

    int step = 1;                                   // 1, 2, 5, 10, 20, 50 ... until the numbers fit
    for (int i = 0; step * perFrame < ImGui::GetFontSize() * 3.0f; ++i) step = (i % 3 == 1) ? step * 5 / 2 : step * 2;
    for (int f = (m.first + step - 1) / step * step; f <= m.last; f += step) {
        char text[16];
        std::snprintf(text, sizeof(text), "%d", f);
        draw->AddLine(ImVec2(toX((float)f), pos.y + ruler), ImVec2(toX((float)f), pos.y + size.y), ImGui::GetColorU32(ImGuiCol_Header));
        draw->AddText(ImVec2(toX((float)f) - ImGui::CalcTextSize(text).x * 0.5f, pos.y + 4.0f), Theme::TextDim(), text);
    }

    // Playhead
    char text[16];
    std::snprintf(text, sizeof(text), "%.0f", m.frame);
    const float x = toX(m.frame), half = ImGui::CalcTextSize(text).x * 0.5f + 6.0f;
    draw->AddLine(ImVec2(x, pos.y + ruler), ImVec2(x, pos.y + size.y), Theme::Accent(), 2.0f);
    draw->AddRectFilled(ImVec2(x - half, pos.y + 2.0f), ImVec2(x + half, pos.y + ruler), Theme::Accent(), 4.0f);
    draw->AddText(ImVec2(x - half + 6.0f, pos.y + 4.0f), Theme::Text(), text);
}

void ShowTimeline(AppState& app, bool* open)
{
    if (ImGui::Begin("Timeline", open)) {
        Buttons(app.motion);
        Frames(app.motion);
    }
    Widgets::FileName("Timeline.cpp");
    ImGui::End();
}
