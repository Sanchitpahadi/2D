#pragma once
#include <vector>
#include <glm/glm.hpp>

struct TileGrid
{
    int width  = 100;
    int height = 100;
    float tileSize = 1.0f;

    std::vector<int> tiles;

    void Init(int w = 100, int h = 100, float size = 1.0f)
    {
        width = w;
        height = h;
        tileSize = size;

        tiles.resize(width * height, 0);
    }

    //  SAFE ACCESS 
    int& Get(int x, int y)
    {
        return tiles[y * width + x];
    }

    bool IsValid(int x, int y) const
    {
        return x >= 0 && y >= 0 && x < width && y < height;
    }

    void Set(int x, int y, int value)
    {
        if (!IsValid(x, y)) return;
        tiles[y * width + x] = value;
    }

    glm::ivec2 WorldToGrid(const glm::vec3& worldPos) const
    {
        return glm::ivec2(
            (int)(worldPos.x / tileSize),
            (int)(worldPos.y / tileSize)
        );
    }

    glm::vec3 GridToWorld(int x, int y) const
    {
        return glm::vec3(
            x * tileSize,
            y * tileSize,
            0.0f
        );
    }

    void Clear()
    {
        std::fill(tiles.begin(), tiles.end(), 0);
    }
};