#pragma once
#include <string>
#include <unordered_map>
#include <memory>
#include "Texture.h"

/* Singleton AssetManager.
   Caches 2D textures by source path so re-loading the same texture
   (e.g. on scene load or multiple sprites) doesn't re-upload to OpenGL.
*/
class AssetManager {
public:
    static AssetManager& Get();

    Texture*    LoadTexture(const std::string& path); // Cached, owns the Texture and GL handle
    std::string GetTexturePath(Texture* tex) const;   // Reverse lookup for scene serialization
    Texture*    GetWhiteTexture();                    // 1x1 default white texture for untextured sprites

    void Clear(); // Drops all cached textures

private:
    AssetManager() = default;

    std::unordered_map<std::string, std::unique_ptr<Texture>> textureCache;
    std::unordered_map<Texture*, std::string>                 texturePathLookup;
    std::unique_ptr<Texture>                                  whiteTexture;
};