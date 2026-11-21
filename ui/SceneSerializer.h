#pragma once

#include <string>
#include "scene.h" 

// Full 2D scene save/load: entities, names, transforms, sprite renderers
// (texture path, color, layer, tiling), box colliders, and rigid bodies.
class SceneSerializer {
public:
    static bool Save(Scene& scene, const std::string& path);
    static bool Load(Scene& scene, const std::string& path);
};
