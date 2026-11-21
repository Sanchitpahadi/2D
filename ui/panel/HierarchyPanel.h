#pragma once

#include "imgui.h"
#include "GameState.h"

// PANEL: Hierarchy
// Component creation/destruction is always delegated to Scene, never done here.
class HierarchyPanel
{
public:
    bool show = true;

    void Show(GameState* gs);
};
