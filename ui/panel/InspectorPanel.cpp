#include "InspectorPanel.h"
#include "AssetManager.h"
#include "SpriteRendererComponent.h"
#include <iostream>

void InspectorPanel::Show(GameState* gs) {
    ImGui::Begin("Inspector", &show, ImGuiWindowFlags_NoCollapse);

    if (!gs->scene || gs->selectedObjectID == -1) {
        ImGui::TextDisabled("Select an entity to view properties");
        ImGui::End();
        return;
    }

    Entity e = (Entity)gs->selectedObjectID;

    if (gs->scene->names.count(e)) {
        char buf[64];
        strncpy(buf, gs->scene->names[e].c_str(), sizeof(buf));
        buf[sizeof(buf)-1] = '\0';
        if (ImGui::InputText("##ename", buf, sizeof(buf)))
            gs->scene->names[e] = buf;
    }
    ImGui::SameLine();
    ImGui::TextDisabled("(#%u)", e);
    ImGui::Separator();

    ShowProperties(e, gs);

    ImGui::End();
}

void InspectorPanel::ShowProperties(Entity e, GameState* gs) {
    Scene* scene = gs->scene;

    if (scene->transforms.count(e)) {
        auto& t = scene->transforms[e];
        if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::DragFloat2("Position", &t.position.x, 0.05f);
            ImGui::DragFloat("Rotation", &t.rotation.z, 1.0f);
            ImGui::DragFloat2("Scale", &t.scale.x, 0.05f);

            if (ImGui::SmallButton("Reset##transform")) {
                t.position = glm::vec3(0.0f);
                t.rotation = glm::vec3(0.0f);
                t.scale    = glm::vec3(1.0f);
            }
        }
    }

    if (scene->spriteRenderers.count(e)) {
        auto& sprite = scene->spriteRenderers[e];
        if (ImGui::CollapsingHeader("Sprite Renderer (2D)", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::ColorEdit4("Tint Color", &sprite.color.r);

            std::string texLabel = sprite.texturePath.empty() ? "None (Solid Color)" : sprite.texturePath;
            ImGui::Text("Texture: %s", texLabel.c_str());

            if (sprite.texture) {
                ImGui::SameLine();
                if (ImGui::SmallButton("Clear##tex")) {
                    sprite.texture = nullptr;
                    sprite.texturePath = "";
                }
            }

            ImGui::SliderInt("Sorting Order", &sprite.sortingOrder, -50, 50);
            ImGui::DragFloat("Tiling", &sprite.tilingFactor, 0.1f, 0.1f, 20.0f);

            ImGui::Checkbox("Flip X", &sprite.flipX);
            ImGui::SameLine(120);
            ImGui::Checkbox("Flip Y", &sprite.flipY);

            ImGui::Spacing();
            if (ImGui::SmallButton("Remove Sprite Renderer")) {
                scene->spriteRenderers.erase(e);
            }
        }
    }

    if (scene->physics.count(e)) {
        auto& ph = scene->physics[e];
        if (ImGui::CollapsingHeader("Rigid Body (2D)", ImGuiTreeNodeFlags_DefaultOpen)) {
            if (ImGui::Checkbox("Static (Fixed)", &ph.isStatic)) {
                if (ph.isStatic) ph.MakeStatic();
                else ph.SetMass(ph.mass <= 0.0f ? 1.0f : ph.mass);
            }

            if (!ph.isStatic) {
                ImGui::Checkbox("Use Gravity", &ph.useGravity);
                float m = ph.mass;
                if (ImGui::DragFloat("Mass", &m, 0.1f, 0.01f, 1000.0f)) {
                    ph.SetMass(m);
                }
                ImGui::DragFloat2("Velocity", &ph.velocity.x, 0.1f);
                ImGui::SliderFloat("Restitution", &ph.restitution, 0.0f, 1.0f, "%.2f");
                ImGui::SliderFloat("Linear Drag", &ph.drag, 0.0f, 5.0f, "%.2f");
            }

            ImGui::Spacing();
            if (ImGui::SmallButton("Remove Rigid Body")) {
                scene->physics.erase(e);
            }
        }
    }

    if (scene->colliders.count(e)) {
        auto& col = scene->colliders[e];
        if (ImGui::CollapsingHeader("Box Collider (2D)", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::DragFloat2("Size", &col.size.x, 0.05f);
            ImGui::DragFloat2("Offset", &col.offset.x, 0.05f);

            ImGui::Spacing();
            if (ImGui::SmallButton("Remove Collider")) {
                scene->colliders.erase(e);
            }
        }
    }

    if (scene->scripts.count(e)) {
        auto& sc = scene->scripts[e];
        if (ImGui::CollapsingHeader("Native Script", ImGuiTreeNodeFlags_DefaultOpen)) {
            ImGui::Text("Script: %s", sc.scriptName.c_str());
            ImGui::TextDisabled("Status: %s", gs->isPlaying ? "Running" : "Idle (press Play)");
        }
    }

    ImGui::Separator();
    ImGui::Spacing();

    if (ImGui::Button("+ Add Component", ImVec2(-1, 28))) {
        ImGui::OpenPopup("AddComponentPopup");
    }

    if (ImGui::BeginPopup("AddComponentPopup")) {
        if (!scene->spriteRenderers.count(e) && ImGui::MenuItem("Sprite Renderer (2D)")) {
            scene->spriteRenderers[e] = SpriteRendererComponent{};
        }
        if (!scene->physics.count(e) && ImGui::MenuItem("Rigid Body")) {
            scene->physics[e] = RigidBodyComponent{};
        }
        if (!scene->colliders.count(e) && ImGui::MenuItem("Box Collider")) {
            scene->colliders[e] = BoxColliderComponent{ glm::vec3(1.0f) };
        }
        ImGui::EndPopup();
    }
}