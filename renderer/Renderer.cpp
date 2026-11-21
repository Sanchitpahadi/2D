#include "Renderer.h"
#include "AssetManager.h"
#include <iostream>
#include <algorithm>
#include <vector>

Renderer::Renderer()
{
}

void Renderer::Init()
{
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Initialize 2D Sprite Shader
    spriteShader.Init("Resources/sprite.vs", "Resources/sprite.fs");

    // Standard 2D Unit Quad vertices (centered at origin, bounds -0.5 to +0.5)
    std::vector<float> quadVerts = {
        -0.5f, -0.5f, 0.0f,  0.0f, 0.0f,
         0.5f, -0.5f, 0.0f,  1.0f, 0.0f,
         0.5f,  0.5f, 0.0f,  1.0f, 1.0f,
        -0.5f,  0.5f, 0.0f,  0.0f, 1.0f
    };
    std::vector<unsigned int> quadIndices = {
        0, 1, 2,
        2, 3, 0
    };

    spriteQuadMesh = std::make_unique<Mesh>();
    spriteQuadMesh->Initc(quadVerts, quadIndices);
}

void Renderer::SetClearColor(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
}

void Renderer::Clear() const
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::SetViewport(int width, int height) const
{
    glViewport(0, 0, width, height);
}

void Renderer::DrawArrays(unsigned int vao, int count) const
{
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, count);
}

void Renderer::Draw(const Mesh& mesh) const
{
    mesh.Bind();
    glDrawElements(GL_TRIANGLES, mesh.GetIndexCount(), GL_UNSIGNED_INT, 0);
}

void Renderer::DrawSprites(const Scene& scene, const Camera& camera, Entity selectedEntity)
{
    if (scene.spriteRenderers.empty() || !spriteQuadMesh)
        return;

    // Collect all valid sprite entities into reusable queue and sort them by sortingOrder
    m_RenderQueue.clear();
    m_RenderQueue.reserve(scene.spriteRenderers.size());

    for (const auto& [entity, sprite] : scene.spriteRenderers)
    {
        if (scene.transforms.count(entity))
        {
            m_RenderQueue.push_back({ entity, sprite.sortingOrder });
        }
    }

    std::sort(m_RenderQueue.begin(), m_RenderQueue.end(), [](const RenderItem& a, const RenderItem& b) {
        if (a.sortingOrder != b.sortingOrder)
            return a.sortingOrder < b.sortingOrder;
        return a.entity < b.entity;
    });

    spriteShader.use();
    spriteShader.setMat4("uView", camera.GetViewMatrix());
    spriteShader.setMat4("uProj", camera.GetProjection());
    spriteShader.setInt("uTexture", 0);

    for (const auto& item : m_RenderQueue)
    {
        Entity e = item.entity;
        const auto& transform = scene.transforms.at(e);
        const auto& sprite = scene.spriteRenderers.at(e);

        spriteShader.setMat4("uModel", transform.GetMatrix());

        glm::vec4 color = sprite.color;
        if ((int)e == selectedEntity)
        {
            // Subtle selection highlight: brighter and slightly warm
            color = glm::vec4(
                std::min(1.0f, color.r * 1.3f + 0.1f),
                std::min(1.0f, color.g * 1.3f + 0.1f),
                std::max(0.0f, color.b * 0.7f),
                color.a
            );
        }

        spriteShader.setVec4("uColor", color);
        spriteShader.setBool("uFlipX", sprite.flipX);
        spriteShader.setBool("uFlipY", sprite.flipY);
        spriteShader.setVec2("uUvMin", sprite.uvMin);
        spriteShader.setVec2("uUvMax", sprite.uvMax);
        spriteShader.setFloat("uTilingFactor", sprite.tilingFactor);

        if (sprite.texture)
        {
            sprite.texture->Bind(0);
            spriteShader.setBool("uUseTexture", true);
        }
        else
        {
            Texture* white = AssetManager::Get().GetWhiteTexture();
            if (white)
                white->Bind(0);
            spriteShader.setBool("uUseTexture", false);
        }

        Draw(*spriteQuadMesh);
    }
}
