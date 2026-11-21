#pragma once
#include <Glad/glad.h>
#include <memory>
#include <vector>

#include "Mesh.h"
#include "scene.h"
#include "Camera.h"
#include "TileGrid.h"
#include "shader.h"

class Renderer
{
public:
    Renderer();
    ~Renderer() = default;

    void Init();
    void SetClearColor(float r, float g, float b, float a);
    void Clear() const;

    void SetViewport(int width, int height) const;

    void DrawArrays(unsigned int vao, int count) const;
    void Draw(const Mesh& mesh) const;

    // 2D Sprite Rendering (sorted by sortingOrder)
    void DrawSprites(const Scene& scene, const Camera& camera, Entity selectedEntity);

    // TileGrid rendering
    void DrawTiles(TileGrid& grid, Camera& camera);

    Shader& GetSpriteShader() { return spriteShader; }

private:
    struct RenderItem {
        Entity entity;
        int sortingOrder;
    };
    std::vector<RenderItem> m_RenderQueue;

    Shader spriteShader;
    std::unique_ptr<Mesh> spriteQuadMesh;
};
