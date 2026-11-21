#pragma once
#include <vector>
#include "Entity.hpp"
#include "AABB.h"

class Scene;

struct Contact { Entity a; Entity b; glm::vec3 normal; float penetration; };

struct EntityAABB {
    Entity entity;
    AABB aabb;
};

class CollisionSystem
{
public:
    const std::vector<Contact>& Detect(Scene& scene);
    void Resolve(Scene& scene, const std::vector<Contact>& contacts);

private:
    std::vector<Contact> m_Contacts;
    std::vector<EntityAABB> m_AABBList;
};