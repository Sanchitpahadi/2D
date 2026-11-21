#pragma once
#include <glm/glm.hpp>
#include <string>

class Texture;

struct SpriteRendererComponent
{
    glm::vec4   color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    Texture*    texture = nullptr;
    std::string texturePath = "";

    float       tilingFactor = 1.0f;
    int         sortingOrder = 0;

    bool        flipX = false;
    bool        flipY = false;

    glm::vec2   uvMin = glm::vec2(0.0f, 0.0f);
    glm::vec2   uvMax = glm::vec2(1.0f, 1.0f);
};
