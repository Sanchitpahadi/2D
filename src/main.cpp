#define STBI_MALLOC(sz) malloc(sz)
#define STBI_FREE(p) free(p)
#define STBI_REALLOC(p, sz) realloc(p, sz)
#define STBI_NO_FAILURE_STRINGS
#define STBI_NO_SIMD 
#define STB_IMAGE_IMPLEMENTATION
#include "std_img.h"

#include"Engine.h"
#include "sphere.h"
#include "PhysicsSystem.h"


int main()
 {
       
   std::vector<float> rectVertices = 
    {
        -0.5f,  0.5f, 0.0f,  0.0f, 1.0f,
         0.5f,  0.5f, 0.0f,  1.0f, 1.0f,
         0.5f, -0.5f, 0.0f,  1.0f, 0.0f,
        -0.5f, -0.5f, 0.0f,  0.0f, 0.0f
    };

    std::vector<unsigned int> rectIndices = 
    {
        0, 1, 2,
        2, 3, 0
    };

    Engine e(1920,1080,"Suck My Brain");

    Scene scene;
    Mesh cubeMesh;
    Shader shader;

    Material groundMaterial;

    Entity ground = scene.CreateEntity();
    scene.names[ground] = "Ground";


    shader.Init("Resources/shader.vs", "Resources/shader.fs");
    e.initEverything(scene);

    cubeMesh.Initc(rectVertices, rectIndices);

    groundMaterial.shader = &shader;
    groundMaterial.color = glm::vec3(1.0f, 1.0f, 0.0f);

    // initializing its material and transform material etc
    scene.transforms[ground] = TransformComponent{};
    scene.meshRenderers[ground] = MeshRendererComponent{};

    scene.meshRenderers[ground].mesh = &cubeMesh;
    scene.meshRenderers[ground].material = &groundMaterial;
    // Aplying the initialized material 
    scene.transforms[ground].position = glm::vec3(0.0f, 0.0f, 0.0f);
    scene.transforms[ground].scale = glm::vec3(1.0f, 1.0f, 1.0f);
    scene.colliders[ground] = BoxColliderComponent{ glm::vec3(1.0f) };  
   
    scene.physics[ground].MakeStatic();

    scene.ground = ground;
   


    e.loop(scene);
    
    return 0;
}