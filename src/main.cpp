#define STBI_MALLOC(sz) malloc(sz)
#define STBI_FREE(p) free(p)
#define STBI_REALLOC(p, sz) realloc(p, sz)
#define STBI_NO_FAILURE_STRINGS
#define STBI_NO_SIMD 
#define STB_IMAGE_IMPLEMENTATION
#include "std_img.h"

#include "Engine.h"
#include "AssetManager.h"
#include <iostream>

// Example 2D Player Controller Script
class PlayerController : public ScriptableEntity
{
public:
    void OnCreate() override
    {
        std::cout << "[PlayerController] Player script attached & started!\n";
    }

    void OnUpdate(float dt) override
    {
        auto& t = GetComponent<TransformComponent>();
        auto& rb = GetComponent<RigidBodyComponent>();
        auto& sprite = GetComponent<SpriteRendererComponent>();

        float moveSpeed = 4.5f;

        // Horizontal movement with A / D or Left / Right
        if (Input::IsKeyPressed(GLFW_KEY_A) || Input::IsKeyPressed(GLFW_KEY_LEFT))
        {
            t.position.x -= moveSpeed * dt;
            sprite.flipX = true;
        }
        if (Input::IsKeyPressed(GLFW_KEY_D) || Input::IsKeyPressed(GLFW_KEY_RIGHT))
        {
            t.position.x += moveSpeed * dt;
            sprite.flipX = false;
        }

        // Jump with Space when grounded
        if (Input::IsKeyPressed(GLFW_KEY_SPACE) && rb.isGrounded)
        {
            rb.velocity.y = 7.0f;
            rb.isGrounded = false;
        }
    }
};

int main()
{
    Engine engine(1600, 900, "2D Game Engine");

    Scene scene;
    engine.initEverything(scene);

    Entity ground = scene.CreateEntity("Ground");
    scene.transforms[ground].position = glm::vec3(0.0f, -2.5f, 0.0f);
    scene.transforms[ground].scale    = glm::vec3(8.0f, 0.8f, 1.0f);

    SpriteRendererComponent groundSprite;
    groundSprite.texture = AssetManager::Get().LoadTexture("Resources/texture/brown.png");
    groundSprite.texturePath = "Resources/texture/brown.png";
    groundSprite.color = glm::vec4(0.35f, 0.7f, 0.35f, 1.0f); // Grass green tint
    groundSprite.sortingOrder = 0;
    scene.spriteRenderers[ground] = groundSprite;

    scene.colliders[ground] = BoxColliderComponent{ glm::vec3(8.0f, 0.8f, 1.0f) };
    scene.physics[ground].MakeStatic();
    scene.ground = ground;

    Entity player = scene.CreateEntity("Player");
    scene.transforms[player].position = glm::vec3(0.0f, 1.0f, 0.0f);
    scene.transforms[player].scale    = glm::vec3(1.0f, 1.0f, 1.0f);

    SpriteRendererComponent playerSprite;
    playerSprite.texture = AssetManager::Get().LoadTexture("Resources/texture/Blue.png");
    playerSprite.texturePath = "Resources/texture/Blue.png";
    playerSprite.color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    playerSprite.sortingOrder = 5;
    scene.spriteRenderers[player] = playerSprite;

    scene.colliders[player] = BoxColliderComponent{ glm::vec3(1.0f, 1.0f, 1.0f) };
    scene.physics[player].SetMass(1.0f);
    scene.physics[player].useGravity = true;
    scene.physics[player].restitution = 0.05f;

    // Attach native gameplay controller
    scene.scripts[player].Bind<PlayerController>("PlayerController");

    engine.loop(scene);

    return 0;
}