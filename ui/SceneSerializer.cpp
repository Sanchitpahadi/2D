#include "SceneSerializer.h"
#include "AssetManager.h"
#include "SpriteRendererComponent.h"

#include "json.hpp"

#include <fstream>
#include <iostream>

using json = nlohmann::json;

static json Vec3ToJson(const glm::vec3& v) { return json::array({ v.x, v.y, v.z }); }
static glm::vec3 JsonToVec3(const json& j) { return glm::vec3(j[0].get<float>(), j[1].get<float>(), j[2].get<float>()); }

static json Vec4ToJson(const glm::vec4& v) { return json::array({ v.r, v.g, v.b, v.a }); }
static glm::vec4 JsonToVec4(const json& j) { return glm::vec4(j[0].get<float>(), j[1].get<float>(), j[2].get<float>(), j[3].get<float>()); }

bool SceneSerializer::Save(Scene& scene, const std::string& path)
{
    json root;
    root["ground"]     = scene.ground;
    root["nextEntity"] = scene.nextEntity;

    json entitiesJson = json::array();

    for (Entity e : scene.entities) {
        json je;
        je["id"]   = e;
        je["name"] = scene.names.count(e) ? scene.names[e] : "Entity";

        if (scene.transforms.count(e)) {
            auto& t = scene.transforms[e];
            je["transform"] = {
                { "position", Vec3ToJson(t.position) },
                { "rotation", Vec3ToJson(t.rotation) },
                { "scale",    Vec3ToJson(t.scale)    }
            };
        }

        if (scene.spriteRenderers.count(e)) {
            auto& s = scene.spriteRenderers[e];
            je["spriteRenderer"] = {
                { "color", Vec4ToJson(s.color) },
                { "texturePath", s.texturePath },
                { "sortingOrder", s.sortingOrder },
                { "flipX", s.flipX },
                { "flipY", s.flipY },
                { "tilingFactor", s.tilingFactor }
            };
        }

        if (scene.colliders.count(e)) {
            auto& c = scene.colliders[e];
            je["collider"] = {
                { "size",   Vec3ToJson(c.size) },
                { "offset", Vec3ToJson(c.offset) }
            };
        }

        if (scene.physics.count(e)) {
            auto& rb = scene.physics[e];
            je["rigidBody"] = {
                { "mass",        rb.mass },
                { "isStatic",    rb.isStatic },
                { "useGravity",  rb.useGravity },
                { "velocity",    Vec3ToJson(rb.velocity) },
                { "restitution", rb.restitution },
                { "drag",        rb.drag }
            };
        }

        entitiesJson.push_back(je);
    }

    root["entities"] = entitiesJson;

    std::ofstream out(path);
    if (!out.is_open()) {
        std::cerr << "[SceneSerializer] Cannot write: " << path << "\n";
        return false;
    }
    out << root.dump(2);
    return true;
}

bool SceneSerializer::Load(Scene& scene, const std::string& path)
{
    std::ifstream in(path);
    if (!in.is_open()) {
        std::cerr << "[SceneSerializer] Cannot open: " << path << "\n";
        return false;
    }

    json root;
    try {
        in >> root;
    } catch (const std::exception& ex) {
        std::cerr << "[SceneSerializer] Parse error: " << ex.what() << "\n";
        return false;
    }

    scene.entities.clear();
    scene.names.clear();
    scene.transforms.clear();
    scene.spriteRenderers.clear();
    scene.colliders.clear();
    scene.physics.clear();

    scene.ground     = root.value("ground", (Entity)0);
    scene.nextEntity = root.value("nextEntity", (Entity)0);

    for (auto& je : root["entities"]) {
        Entity e = je["id"].get<Entity>();
        scene.entities.push_back(e);
        scene.names[e] = je.value("name", std::string("Entity"));

        if (je.contains("transform")) {
            TransformComponent t;
            t.position = JsonToVec3(je["transform"]["position"]);
            t.rotation = JsonToVec3(je["transform"]["rotation"]);
            t.scale    = JsonToVec3(je["transform"]["scale"]);
            scene.transforms[e] = t;
        }

        if (je.contains("spriteRenderer")) {
            SpriteRendererComponent s;
            s.color = JsonToVec4(je["spriteRenderer"]["color"]);
            s.texturePath = je["spriteRenderer"].value("texturePath", "");
            s.sortingOrder = je["spriteRenderer"].value("sortingOrder", 0);
            s.flipX = je["spriteRenderer"].value("flipX", false);
            s.flipY = je["spriteRenderer"].value("flipY", false);
            s.tilingFactor = je["spriteRenderer"].value("tilingFactor", 1.0f);

            if (!s.texturePath.empty()) {
                s.texture = AssetManager::Get().LoadTexture(s.texturePath);
            }
            scene.spriteRenderers[e] = s;
        }

        if (je.contains("collider")) {
            BoxColliderComponent c;
            c.size = JsonToVec3(je["collider"]["size"]);
            c.offset = JsonToVec3(je["collider"]["offset"]);
            scene.colliders[e] = c;
        }

        if (je.contains("rigidBody")) {
            RigidBodyComponent rb;
            rb.mass        = je["rigidBody"].value("mass", 1.0f);
            rb.isStatic    = je["rigidBody"].value("isStatic", false);
            rb.useGravity  = je["rigidBody"].value("useGravity", true);
            rb.restitution = je["rigidBody"].value("restitution", 0.2f);
            rb.drag        = je["rigidBody"].value("drag", 0.0f);
            rb.velocity    = JsonToVec3(je["rigidBody"]["velocity"]);
            scene.physics[e] = rb;
        }
    }

    return true;
}
