#pragma once
#include "Entity.hpp"
#include <type_traits>

class Scene;
struct TransformComponent;
struct SpriteRendererComponent;
struct RigidBodyComponent;
struct BoxColliderComponent;

class ScriptableEntity
{
public:
    virtual ~ScriptableEntity() = default;

    template<typename T>
    T& GetComponent();

    template<typename T>
    bool HasComponent();

    Entity entity = (Entity)-1;
    Scene* scene  = nullptr;

protected:
    virtual void OnCreate() {}
    virtual void OnUpdate(float dt) {}
    virtual void OnDestroy() {}

    friend class Scene;
};
