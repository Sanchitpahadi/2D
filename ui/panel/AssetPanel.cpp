#include "AssetPanel.h"
#include "AssetManager.h"
#include "SceneSerializer.h"
#include "Texture.h"
#include "scene.h"
#include <imgui.h>
#include <algorithm>
#include <cstring>
#include <filesystem>

namespace fs = std::filesystem;

namespace {
bool HasExt(const std::string& path, const std::string& ext) {
    if (path.size() < ext.size()) return false;
    std::string tail = path.substr(path.size() - ext.size());
    std::transform(tail.begin(), tail.end(), tail.begin(), ::tolower);
    return tail == ext;
}
}

void AssetPanel::Init(const std::string& assetRoot) {
    browser.Init(assetRoot);

    strncpy(rootPathBuf, assetRoot.c_str(), sizeof(rootPathBuf) - 1);
    rootPathBuf[sizeof(rootPathBuf) - 1] = '\0';

    browser.SetOnSelect([this](const std::string& path) {
        pendingPick = path;
    });
}

void AssetPanel::SpawnSpriteEntity(Scene& scene, const std::string& texPath) {
    Texture* tex = AssetManager::Get().LoadTexture(texPath);
    if (!tex) return;

    std::string filename = fs::path(texPath).stem().string();
    Entity e = scene.CreateEntity(filename);

    SpriteRendererComponent sprite;
    sprite.texture = tex;
    sprite.texturePath = texPath;
    sprite.color = glm::vec4(1.0f);
    sprite.sortingOrder = 0;

    scene.spriteRenderers[e] = sprite;

    // Default scale 1x1 or proportional to aspect ratio
    float aspect = tex->GetHeight() > 0 ? static_cast<float>(tex->GetWidth()) / static_cast<float>(tex->GetHeight()) : 1.0f;
    scene.transforms[e].scale = glm::vec3(aspect, 1.0f, 1.0f);
    scene.colliders[e] = BoxColliderComponent{ glm::vec3(aspect, 1.0f, 1.0f) };
}

void AssetPanel::ApplyTextureToSelected(Scene& scene, Entity selected, const std::string& texPath) {
    if (selected == static_cast<Entity>(-1)) return;

    Texture* tex = AssetManager::Get().LoadTexture(texPath);
    if (!tex) return;

    // Apply to 2D SpriteRenderer
    auto& sprite = scene.spriteRenderers[selected];
    sprite.texture = tex;
    sprite.texturePath = texPath;
}

void AssetPanel::Render(Scene& scene, Entity selectedEntity) {
    browser.Render();

    ImGui::Begin("Asset Manager", &open);

    ImGui::InputText("Root Folder", rootPathBuf, sizeof(rootPathBuf));
    ImGui::SameLine();
    if (ImGui::Button("Go"))
        browser.Init(rootPathBuf);

    ImGui::Separator();

    if (!pendingPick.empty()) {
        ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1.0f), "Picked: %s", pendingPick.c_str());

        if (HasExt(pendingPick, ".png") || HasExt(pendingPick, ".jpg") || HasExt(pendingPick, ".jpeg")) {
            if (ImGui::Button("+ Spawn as 2D Sprite")) {
                SpawnSpriteEntity(scene, pendingPick);
                pendingPick.clear();
            }
            ImGui::SameLine();
            ImGui::BeginDisabled(selectedEntity == static_cast<Entity>(-1));
            if (ImGui::Button("Apply Texture to Selected")) {
                ApplyTextureToSelected(scene, selectedEntity, pendingPick);
                pendingPick.clear();
            }
            ImGui::EndDisabled();
        }

        ImGui::SameLine();
        if (ImGui::Button("Clear"))
            pendingPick.clear();
    } else {
        ImGui::TextDisabled("Select an image in the File Browser to spawn or apply.");
    }

    ImGui::Separator();

    if (selectedEntity != static_cast<Entity>(-1) && scene.spriteRenderers.count(selectedEntity)) {
        auto& sprite = scene.spriteRenderers[selectedEntity];
        ImGui::Text("Selected 2D Sprite");
        ImGui::ColorEdit4("Color##AssetPanel", &sprite.color.r);
        ImGui::SliderInt("Layer##AssetPanel", &sprite.sortingOrder, -10, 10);
        ImGui::Checkbox("Flip X", &sprite.flipX);
        ImGui::SameLine();
        ImGui::Checkbox("Flip Y", &sprite.flipY);
    }

    ImGui::Separator();
    static char scenePathBuf[256] = "Scenes/scene.json";
    ImGui::InputText("Scene Path", scenePathBuf, sizeof(scenePathBuf));

    if (ImGui::Button("Save Scene"))
        SceneSerializer::Save(scene, scenePathBuf);
    ImGui::SameLine();
    if (ImGui::Button("Load Scene"))
        SceneSerializer::Load(scene, scenePathBuf);

    ImGui::End();
}