#include <Glad/glad.h>
#include <GLFW/glfw3.h>
#include "AppState.h"
#include "Triangle.h"
#include "ui/Ui.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <string>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

static std::string g_LastError;

static int Fail(const std::string& problem)
{
    const std::string text = problem + "\n\n" + g_LastError;
    std::fprintf(stderr, "%s\n", text.c_str());
#ifdef _WIN32
    MessageBoxA(nullptr, text.c_str(), "UI Triangle", MB_OK | MB_ICONERROR);
#endif
    return 1;
}

// Started from a shortcut or an IDE: go to the program's own folder, where Resources is
static void FindResources(const char* program)
{
    namespace fs = std::filesystem;
    std::error_code error;
    if (fs::exists("Resources", error)) return;
    const fs::path folder = fs::path(program).parent_path();
    if (!folder.empty()) fs::current_path(folder, error);
}

static void Advance(MotionSettings& m, float seconds)
{
    if (!m.playing) return;
    const float length = (float)std::max(1, m.last - m.first);
    m.frame = m.first + std::fmod(std::max(0.0f, m.frame - m.first) + seconds * m.fps, length);
}

int main(int, char** argv)
{
    FindResources(argv[0]);

    glfwSetErrorCallback([](int, const char* text) { g_LastError = text; });
    if (!glfwInit()) return Fail("Could not start the window system.");
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    glfwWindowHint(GLFW_SAMPLES, 4);                 // smooth edges
    GLFWwindow* window = glfwCreateWindow(1440, 860, "UI Triangle", nullptr, nullptr);
    if (!window) {                                   // some drivers have no smooth edges to offer
        glfwWindowHint(GLFW_SAMPLES, 0);
        window = glfwCreateWindow(1440, 860, "UI Triangle", nullptr, nullptr);
    }
    if (!window) return Fail("Could not open the window. This needs OpenGL 3.3; install the newest graphics driver.");
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return Fail("Could not load OpenGL.");
    if (!Triangle::Init()) return Fail("The shaders in Triangle.cpp did not compile.");

    AppState app;
    Ui::Init(window);

    double last = glfwGetTime();
    while (!glfwWindowShouldClose(window) && !app.quit)
    {
        glfwPollEvents();
        const double now = glfwGetTime();
        Advance(app.motion, (float)(now - last));
        last = now;

        int width, height, pixelsX, pixelsY;
        glfwGetWindowSize(window, &width, &height);
        glfwGetFramebufferSize(window, &pixelsX, &pixelsY);
        if (width == 0 || height == 0) { glfwWaitEvents(); continue; }

        Ui::Build(app);                                        
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        Triangle::Draw(app, height, (float)pixelsX / width);   
        glViewport(0, 0, pixelsX, pixelsY);
        Ui::Render();                                          
        glfwSwapBuffers(window);
    }

    Ui::Shutdown();
    Triangle::Shutdown();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
