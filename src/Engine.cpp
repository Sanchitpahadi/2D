#include "Engine.h"
#include "AssetManager.h"
#include "SceneSerializer.h"
#include <iostream>


Engine::Engine(int w, int h, const char* ti)
    : width(w), height(h), title(ti),
      window(new Window(w, h, ti))
{
}

Engine::~Engine()
{
    delete window;
}


void Engine::initEverything(Scene& scene)
{
   
    render.Init();
    Input::Init(window->GetNativeWindow());
    ui.init(window->GetNativeWindow());

    
    ui.GetGameState().scene = &scene;

    
    ui.GetGameState().onSave = [this, &scene]() {
        const std::string& path = ui.GetGameState().currentScenePath;
        std::cout << "[Engine] Saving Scene: " << path << "\n";
        if (!SceneSerializer::Save(scene, path))
            std::cerr << "[Engine] Save FAILED: " << path << "\n";
    };

    ui.GetGameState().onLoad = [this, &scene]() {
        const std::string& path = ui.GetGameState().currentScenePath;
        std::cout << "[Engine] Loading Scene: " << path << "\n";
        if (!SceneSerializer::Load(scene, path))
            std::cerr << "[Engine] Load FAILED: " << path << "\n";
    };

    ui.GetGameState().onNew = [this, &scene]() {
        std::cout << "[Engine] Creating New Scene\n";
        scene.entities.clear();
        scene.names.clear();
        scene.transforms.clear();
        scene.spriteRenderers.clear();
        scene.colliders.clear();
        scene.physics.clear();
        scene.scripts.clear();
        AssetManager::Get().Clear();
    };

    camera.Position = glm::vec2(0.0f, 0.0f);
    camera.SetOrthographic(static_cast<float>(width) / static_cast<float>(height), 5.0f);
    glViewport(0, 0, width, height);

    // 5. Initialize Tile Grid & Mesh Resources
    grid.Init(10, 10, 1.0f);
    quadMesh.Initc(rectVertices, rectIndices);
    tileShader.Init("Resources/tile.vs", "Resources/tile.fs");
    tileRenderer.Init(tileShader, &quadMesh);

    // 6. Initialize Editor Asset Browser Panel
    assetPanel.Init("Resources");
}


void Engine::ApplyGameStateLogic(Scene& scene)
{
    auto& gs = ui.GetGameState();

    // Transition: Stopped -> Playing
    if (gs.isPlaying && !wasPlaying)
    {
        std::cout << "[Engine] Game Runtime STARTED (Playing)\n";
        scene.OnRuntimeStart();
        wasPlaying = true;
    }
    // Transition: Playing -> Stopped
    else if (!gs.isPlaying && wasPlaying)
    {
        std::cout << "[Engine] Game Runtime STOPPED\n";
        scene.OnRuntimeStop();
        wasPlaying = false;
        gs.isPaused = false;
    }
}


void Engine::loop(Scene& scene)
{
    Entity selectedEntity  = static_cast<Entity>(-1);
    bool   wasMousePressed = false;
    double lastMouseX      = 0.0;
    double lastMouseY      = 0.0;
    bool   isFirstMouse    = true;

    GLFWwindow* nativeWin = window->GetNativeWindow();

    while (!window->ShouldClose())
    {
        int curW = width;
        int curH = height;
        glfwGetFramebufferSize(nativeWin, &curW, &curH);
        if (curW > 0 && curH > 0 && (curW != width || curH != height))
        {
            width  = curW;
            height = curH;
            glViewport(0, 0, width, height);
            camera.SetAspectRatio(static_cast<float>(width) / static_cast<float>(height));
        }

        render.SetClearColor(0.14f, 0.14f, 0.18f, 1.0f);
        render.Clear();

        float deltaTime = t.Delta();
        totalTime += deltaTime;

        ApplyGameStateLogic(scene);

        const ImGuiIO& io = ImGui::GetIO();

        // Keyboard navigation (WASD pan, Q/E zoom)
        if (!io.WantCaptureKeyboard)
        {
            camera.ProcessKeyboard(nativeWin, deltaTime);
        }

        // Mouse cursor tracking
        double mx = 0.0;
        double my = 0.0;
        glfwGetCursorPos(nativeWin, &mx, &my);
        if (isFirstMouse)
        {
            lastMouseX   = mx;
            lastMouseY   = my;
            isFirstMouse = false;
        }
        glm::vec2 mouseDelta(static_cast<float>(mx - lastMouseX), static_cast<float>(my - lastMouseY));
        lastMouseX = mx;
        lastMouseY = my;

        // Middle-mouse drag to pan camera
        bool middleDown = (glfwGetMouseButton(nativeWin, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS);
        if (middleDown && !io.WantCaptureMouse)
        {
            camera.ProcessMousePan(mouseDelta);
        }

        // Scroll wheel to zoom camera
        if (!io.WantCaptureMouse && io.MouseWheel != 0.0f)
        {
            camera.ProcessMouseScroll(io.MouseWheel);
        }

    
        if (ui.IsPlaying() && !ui.IsPaused())
        {
            scene.OnRuntimeUpdate(deltaTime);
            physics.Update(scene, deltaTime);
        }

        bool mouseDown = (glfwGetMouseButton(nativeWin, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS);
        if (mouseDown && !wasMousePressed)
        {
            if (!io.WantCaptureMouse)
            {
                glm::vec2 clickPos(static_cast<float>(mx), static_cast<float>(my));
                glm::vec2 worldPos = camera.ScreenToWorld(clickPos, width, height);
                selectedEntity = PickEntity2D(worldPos, scene);
            }
        }
        wasMousePressed = mouseDown;

        if (selectedEntity != static_cast<Entity>(-1))
        {
            ui.SetSelectedEntity(selectedEntity);
        }

        // 2D Sprite Rendering (Sorted by sortingOrder)
        render.DrawSprites(scene, camera, selectedEntity);

        // 2D Tile Grid Background
        tileRenderer.Draw(grid, camera);


        ui.newFrame();
        ui.basic();
        assetPanel.Render(scene, selectedEntity);
        ui.rendering();

        
        window->SwapBuffers();
        window->PollEvents();
    }
}