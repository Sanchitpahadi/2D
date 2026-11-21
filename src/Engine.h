#pragma once

#include <iostream>

#include "Glad/glad.h" 
#include <GLFW/glfw3.h>

#include <glm/glm.hpp> 
#include <glm/gtc/matrix_transform.hpp> 
#include <glm/gtc/type_ptr.hpp> 

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

#include "Texture.h"
#include "TextRenderer.h"
#include "shader.h"

    
#include"Window.hpp"
#include"vertices.h"
#include"Renderer.h"
#include"Mesh.h"
#include "Camera.h"
#include "Deimgui.h"
#include"scene.h"
#include "Timer.h"
#include "FileBrowser.h"

#include"transform.h"
#include"picking.h"

#include "PhysicsSystem.h"

#include "AssetPanel.h"
#include "TileRenderer.h"
#include "Input.h"
#include "SpriteRendererComponent.h"
#include "ScriptableEntity.h"
#include "NativeScriptComponent.h"

class Engine
{
public:
    Engine(int w, int h, const char* title);
    ~Engine();

    void initEverything(Scene& scene);
    void loop(Scene& scene);

private:
    //  Core systems 
       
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

    int   width, height;
    const char* title;

    Window*   window   = nullptr;
    Deimgui   ui;
    Renderer  render;
    Camera    camera;
    Timer     t;
    float totalTime = 0.0f;

    PhysicsSystem physics;

    Shader tileShader;
    Mesh quadMesh;

    TileGrid grid;
    TileRenderer tileRenderer;
    AssetPanel assetPanel;

    bool wasPlaying = false;
    void ApplyGameStateLogic(Scene& scene);

};
