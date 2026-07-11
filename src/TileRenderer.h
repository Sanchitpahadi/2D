#pragma once
#include "TileGrid.h"
#include "shader.h"
#include "Mesh.h"
#include "Camera.h"

class TileRenderer
{
public:
    void Init(Shader s, Mesh* quad)
    {
        shader = s;
        quadMesh = quad;

        std::cout << "TIleREnderer init called";
    }

    void Draw(TileGrid& grid, Camera& camera)
    {
        glm::mat4 view = camera.GetViewMatrix();
        glm::mat4 proj = camera.GetProjection();

        shader.use();
        for (int x = 0; x < grid.width; x++)
        {
            for (int y = 0; y < grid.height; y++)
            {
                int type = grid.tiles[y * grid.width + x];

             if (y < 30) grid.Set(x, y, 1);      
             else if (y < 60) grid.Set(x, y, 2); 
             else grid.Set(x, y, 3);             
            glm::vec3 pos(
                    x * grid.tileSize,
                    y * grid.tileSize,
                    0.1f
                );

                glm::mat4 model = glm::translate(glm::mat4(1.0f), pos);
                model = glm::scale(model, glm::vec3(grid.tileSize));
                shader.setMat4("uProj", proj);
                shader.setMat4("uView", view);
                shader.setMat4("uModel", model);
                shader.setInt("uType", type);
                quadMesh->Bind();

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
    Shader shader ;
    Mesh* quadMesh = nullptr;
};