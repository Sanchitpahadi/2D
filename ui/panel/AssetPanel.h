#pragma once
#include <string>
#include "FileBrowser.h"
#include "shader.h"
#include "scene.h"

class AssetPanel {
public:
    void Init(const std::string& assetRoot);
    void Render(Scene& scene, Entity selectedEntity);

    bool open = true;

private:
    FileBrowser browser;
    std::string pendingPick;
    char rootPathBuf[256] = "Resources";

    void SpawnSpriteEntity(Scene& scene, const std::string& texPath);
    void ApplyTextureToSelected(Scene& scene, Entity selected, const std::string& texPath);
};