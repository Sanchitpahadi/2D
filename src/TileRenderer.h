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
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 proj = camera.GetProjection();

        shader.use();

        shader.setMat4("uProj", proj);
        shader.setMat4("uView", view);

        gridtex.Bind(0);
        shader.setInt("uTexture", 0);

        quadMesh->Bind();

        for (int x = 0; x < grid.width; x++)
        {
            for (int y = 0; y < grid.height; y++)
            {
                int type;

                if(x %2 ==0 &&y %2 ==0) type = 1;
                else type =3 ;

                glm::vec3 pos(
                    x * grid.tileSize,
                    y * grid.tileSize,
                    0.0f
                );

                glm::mat4 model = glm::translate(glm::mat4(1.0f), pos);
                model = glm::scale(model, glm::vec3(grid.tileSize));

                shader.setMat4("uModel", model);
                shader.setInt("uType", type);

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