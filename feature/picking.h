#pragma once
#include <glm/glm.hpp>
#include <cmath>
#include "scene.h"

// Direct 2D point-in-bounding-box entity picking
inline int PickEntity2D(const glm::vec2& worldPos, Scene& scene)
{
    int picked = -1;

    // Search entities (last rendered/highest ID selected first if overlapping)
    for (int i = static_cast<int>(scene.entities.size()) - 1; i >= 0; --i)
    {
        Entity e = scene.entities[i];
        if (!scene.transforms.count(e)) continue;

        const auto& tr = scene.transforms[e];
        glm::vec2 half = glm::vec2(std::abs(tr.scale.x), std::abs(tr.scale.y)) * 0.5f;
        glm::vec2 boxMin = glm::vec2(tr.position.x, tr.position.y) - half;
        glm::vec2 boxMax = glm::vec2(tr.position.x, tr.position.y) + half;

        if (worldPos.x >= boxMin.x && worldPos.x <= boxMax.x &&
            worldPos.y >= boxMin.y && worldPos.y <= boxMax.y)
        {
            picked = static_cast<int>(e);
            break;
        }
    }
    return picked;
}