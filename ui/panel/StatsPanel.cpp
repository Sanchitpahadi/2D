#include "StatsPanel.h"
#include "scene.h"

void StatsPanel::Show(GameState* gs)
{
    ImGui::SetNextWindowDockID(ImGui::GetID("MyDockSpace"), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(400, 150), ImGuiCond_FirstUseEver);
    ImGui::Begin("Stats", &show, ImGuiWindowFlags_NoCollapse);

    ImGuiIO& io = ImGui::GetIO();
    ImGui::Text("FPS: %.1f", io.Framerate);
    ImGui::SameLine(150);
    ImGui::Text("Frame Time: %.3f ms", 1000.0f / (io.Framerate > 0.0f ? io.Framerate : 60.0f));
    ImGui::Separator();

    int spriteCount = 0;
    if (gs->scene) {
        spriteCount = static_cast<int>(gs->scene->spriteRenderers.size());
    }

    int totalVerts = spriteCount * 4;
    int totalTris  = spriteCount * 2;

    ImGui::Text("Vertices: %d", totalVerts);
    ImGui::SameLine(150);
    ImGui::Text("Triangles: %d", totalTris);

    ImGui::Text("Sprite Draws: %d", spriteCount);
    ImGui::SameLine(150);
    ImGui::Text("Sprites: %d", spriteCount);
    ImGui::Separator();

    if (gs->scene) {
        ImGui::Text("Entities: %d", static_cast<int>(gs->scene->entities.size()));
        ImGui::SameLine(150);
        ImGui::Text("Scripts: %d", static_cast<int>(gs->scene->scripts.size()));

        ImGui::Text("Rigid Bodies: %d", static_cast<int>(gs->scene->physics.size()));
        ImGui::SameLine(150);
        ImGui::Text("Colliders: %d", static_cast<int>(gs->scene->colliders.size()));
        ImGui::Separator();
    }

    if      (gs->isPlaying && !gs->isPaused)
        ImGui::TextColored(ImVec4(0.2f, 1.0f, 0.2f, 1.0f), "PLAYING");
    else if (gs->isPlaying &&  gs->isPaused)
        ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "PAUSED");
    else
        ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "STOPPED");

    ImGui::End();
}