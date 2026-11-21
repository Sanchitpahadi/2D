#pragma once
#include <vector>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <type_traits>
#include "Entity.hpp"
#include "transform.h"
#include "SpriteRendererComponent.h"
#include "RigidBodyComponent.h"
#include "BoxColliderComponent.h"
#include "ScriptableEntity.h"
#include "NativeScriptComponent.h"

class Scene
{
public:
    std::unordered_map<Entity, TransformComponent>      transforms;
    std::unordered_map<Entity, SpriteRendererComponent> spriteRenderers;
    std::unordered_map<Entity, RigidBodyComponent>      physics;     
    std::unordered_map<Entity, BoxColliderComponent>    colliders;  
    std::unordered_map<Entity, NativeScriptComponent>   scripts;
    std::unordered_map<Entity, std::string>             names;

    Entity CreateEntity(const std::string& name = "Entity")
    {
        Entity id = nextEntity++;
        entities.push_back(id);
        names[id]      = name;
        transforms[id] = TransformComponent{};
        return id;
    }

    void DestroyEntity(Entity e)
    {
        entities.erase(std::remove(entities.begin(), entities.end(), e), entities.end());
        names.erase(e);
        transforms.erase(e);
        spriteRenderers.erase(e);
        colliders.erase(e);
        physics.erase(e);

        if (scripts.count(e)) {
            if (scripts[e].Instance && scripts[e].DestroyScript) {
                scripts[e].Instance->OnDestroy();
                scripts[e].DestroyScript(&scripts[e]);
            }
            scripts.erase(e);
        }
    }

    void OnRuntimeStart()
    {
        for (auto& [e, nsc] : scripts)
        {
            if (!nsc.Instance && nsc.InstantiateScript)
            {
                nsc.Instance = nsc.InstantiateScript();
                nsc.Instance->entity = e;
                nsc.Instance->scene = this;
                nsc.Instance->OnCreate();
            }
        }
    }

    void OnRuntimeUpdate(float dt)
    {
        for (auto& [e, nsc] : scripts)
        {
            if (nsc.Instance)
            {
                nsc.Instance->OnUpdate(dt);
            }
        }
    }

    void OnRuntimeStop()
    {
        for (auto& [e, nsc] : scripts)
        {
            if (nsc.Instance)
            {
                nsc.Instance->OnDestroy();
                if (nsc.DestroyScript)
                    nsc.DestroyScript(&nsc);
                nsc.Instance = nullptr;
            }
        }
    }

    Entity nextEntity = 0;
    std::vector<Entity> entities;
    Entity ground = 0;
};

// Inline implementations of ScriptableEntity template methods
template<typename T>
T& ScriptableEntity::GetComponent()
{
    if constexpr (std::is_same_v<T, TransformComponent>) return scene->transforms[entity];
    else if constexpr (std::is_same_v<T, SpriteRendererComponent>) return scene->spriteRenderers[entity];
    else if constexpr (std::is_same_v<T, RigidBodyComponent>) return scene->physics[entity];
    else if constexpr (std::is_same_v<T, BoxColliderComponent>) return scene->colliders[entity];
}

template<typename T>
bool ScriptableEntity::HasComponent()
{
    if constexpr (std::is_same_v<T, TransformComponent>) return scene->transforms.count(entity) > 0;
    else if constexpr (std::is_same_v<T, SpriteRendererComponent>) return scene->spriteRenderers.count(entity) > 0;
    else if constexpr (std::is_same_v<T, RigidBodyComponent>) return scene->physics.count(entity) > 0;
    else if constexpr (std::is_same_v<T, BoxColliderComponent>) return scene->colliders.count(entity) > 0;
    return false;
}