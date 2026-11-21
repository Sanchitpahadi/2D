#pragma once
#include "TileGrid.h"
#include "shader.h"
#include "Mesh.h"
#include "Camera.h"
#include "Texture.h"

class TileRenderer
{
public:
    void Init(Shader s, Mesh* quad)
    {
        shader = s;
        quadMesh = quad;
    }

    void Draw(TileGrid& grid, Camera& camera)
    {
        if (grid.width <= 0 || grid.height <= 0 || !quadMesh)
            return;

        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 proj = camera.GetProjection();

        shader.use();

        shader.setMat4("uProj", proj);
        shader.setMat4("uView", view);

        gridtex.Bind(0);
        shader.setInt("uTexture", 0);

        quadMesh->Bind();

        int uModelLoc = shader.GetUniformLocation("uModel");
        int uTypeLoc  = shader.GetUniformLocation("uType");

        for (int x = 0; x < grid.width; x++)
        {
            for (int y = 0; y < grid.height; y++)
            {
                int type = (x % 2 == 0 && y % 2 == 0) ? 1 : 3;

                glm::vec3 pos(
                    x * grid.tileSize,
                    y * grid.tileSize,
                    0.0f
                );

                glm::mat4 model = glm::translate(glm::mat4(1.0f), pos);
                model = glm::scale(model, glm::vec3(grid.tileSize));

                if (uModelLoc != -1)
                    glUniformMatrix4fv(uModelLoc, 1, GL_FALSE, glm::value_ptr(model));
                if (uTypeLoc != -1)
                    glUniform1i(uTypeLoc, type);

                glDrawElements(
                    GL_TRIANGLES,
                    quadMesh->GetIndexCount(),
                    GL_UNSIGNED_INT,
                    0
                );
            }
        }
    }

private:
    Shader shader;
    Mesh* quadMesh = nullptr;
    Texture gridtex = Texture("Resources/texture/container.png");
};