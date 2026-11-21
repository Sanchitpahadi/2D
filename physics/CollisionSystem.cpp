#include "CollisionSystem.h"
#include "scene.h"
#include <unordered_map>
#include <algorithm>

const std::vector<Contact>& CollisionSystem::Detect(Scene& scene)
{
    m_Contacts.clear();
    m_AABBList.clear();
    m_AABBList.reserve(scene.colliders.size());

    for (const auto& [entity, col] : scene.colliders) {
        auto it = scene.transforms.find(entity);
        if (it == scene.transforms.end()) continue;
        const auto& t = it->second;
        m_AABBList.push_back({ entity, ComputeAABB(t.position, t.scale, col.size, col.offset) });
    }

    const size_t count = m_AABBList.size();
    for (size_t i = 0; i < count; ++i) {
        for (size_t j = i + 1; j < count; ++j) {
            Entity a = m_AABBList[i].entity;
            Entity b = m_AABBList[j].entity;

            auto itPhysA = scene.physics.find(a);
            auto itPhysB = scene.physics.find(b);
            if (itPhysA == scene.physics.end() && itPhysB == scene.physics.end()) continue;

            bool aStatic = (itPhysA != scene.physics.end()) ? itPhysA->second.isStatic : true;
            bool bStatic = (itPhysB != scene.physics.end()) ? itPhysB->second.isStatic : true;
            if (aStatic && bStatic) continue;

            glm::vec3 normal; float pen;
            if (IntersectAABB(m_AABBList[i].aabb, m_AABBList[j].aabb, normal, pen))
                m_Contacts.push_back({ a, b, normal, pen });
        }
    }
    return m_Contacts;
}

void CollisionSystem::Resolve(Scene& scene, const std::vector<Contact>& contacts)
{
    for (const auto& c : contacts) {
        if (!scene.transforms.count(c.a) || !scene.transforms.count(c.b)) continue;

        RigidBodyComponent dummy; dummy.invMass = 0.0f;
        RigidBodyComponent& rbA = scene.physics.count(c.a) ? scene.physics[c.a] : dummy;
        RigidBodyComponent& rbB = scene.physics.count(c.b) ? scene.physics[c.b] : dummy;

        float totalInvMass = rbA.invMass + rbB.invMass;
        if (totalInvMass <= 0.0f) continue;

        auto& tA = scene.transforms[c.a];
        auto& tB = scene.transforms[c.b];

        // positional correction
        glm::vec3 correction = c.normal * c.penetration;
        tA.position -= correction * (rbA.invMass / totalInvMass);
        tB.position += correction * (rbB.invMass / totalInvMass);

        // impulse along normal
        glm::vec3 relVel = rbB.velocity - rbA.velocity;
        float velAlongNormal = glm::dot(relVel, c.normal);
        if (velAlongNormal > 0.0f) continue;

        float restitution = std::min(rbA.restitution, rbB.restitution);
        float impulseMag = -(1.0f + restitution) * velAlongNormal / totalInvMass;
        glm::vec3 impulse = impulseMag * c.normal;

        rbA.velocity -= impulse * rbA.invMass;
        rbB.velocity += impulse * rbB.invMass;

        if (c.normal.y < -0.5f) rbB.isGrounded = true;
        if (c.normal.y >  0.5f) rbA.isGrounded = true;
    }
}