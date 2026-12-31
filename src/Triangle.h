#pragma once
#include "AppState.h"

// All of the OpenGL in this program
namespace Triangle
{
    bool Init();                                     // once, after the window is open
    void Draw(const AppState& app, int windowHeight, float pixelRatio); // every frame
    void Shutdown();
}
