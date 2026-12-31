#pragma once
#include "AppState.h"

struct GLFWwindow;

namespace Ui
{
    void Init(GLFWwindow* window);
    void Build(AppState& app);   // all panels, every frame
    void Render();               // draws what Build made
    void Shutdown();
}
