#pragma once
#include <string>
#include <typeinfo>
#include "ScriptableEntity.h"

struct NativeScriptComponent
{
    ScriptableEntity* Instance = nullptr;
    std::string scriptName = "None";

    ScriptableEntity* (*InstantiateScript)() = nullptr;
    void (*DestroyScript)(NativeScriptComponent*) = nullptr;

    template<typename T>
    void Bind(const std::string& name = "")
    {
        scriptName = name.empty() ? typeid(T).name() : name;
        InstantiateScript = []() -> ScriptableEntity* { return static_cast<ScriptableEntity*>(new T()); };
        DestroyScript = [](NativeScriptComponent* nsc) {
            delete nsc->Instance;
            nsc->Instance = nullptr;
        };
    }
};
