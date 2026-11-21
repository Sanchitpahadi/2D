#include "AssetManager.h"
#include <iostream>

AssetManager& AssetManager::Get() {
    static AssetManager inst;
    return inst;
}

Texture* AssetManager::LoadTexture(const std::string& path) {
    auto it = textureCache.find(path);
    if (it != textureCache.end()) return it->second.get();

    auto tex = std::make_unique<Texture>(path.c_str());
    Texture* raw = tex.get();
    texturePathLookup[raw] = path;
    textureCache[path] = std::move(tex);
    return raw;
}

std::string AssetManager::GetTexturePath(Texture* tex) const {
    auto it = texturePathLookup.find(tex);
    return it != texturePathLookup.end() ? it->second : std::string();
}

Texture* AssetManager::GetWhiteTexture() {
    if (!whiteTexture) {
        whiteTexture = std::make_unique<Texture>(0xffffffff); // 1x1 solid white RGBA
    }
    return whiteTexture.get();
}

void AssetManager::Clear() {
    textureCache.clear();
    texturePathLookup.clear();
    whiteTexture.reset();
}