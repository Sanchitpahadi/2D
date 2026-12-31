#pragma once
#include "AppState.h"

// Panels that can be docked, closed and moved. Each one is listed in the table at the top of Ui.cpp.
void ShowOutliner(AppState& app, bool* open);      // Outliner.cpp
void ShowProperties(AppState& app, bool* open);    // Properties.cpp
void ShowTimeline(AppState& app, bool* open);      // Timeline.cpp
void ShowStyleEditor(AppState& app, bool* open);   // StyleEditor.cpp
void ShowMyPanel(AppState& app, bool* open);       // MyPanel.cpp   <- your experiments

// Fixed parts of the window
float TopBarHeight();
void  ShowTopBar(AppState& app);                   // TopBar.cpp
float StatusBarHeight();
void  ShowStatusBar(AppState& app);                // StatusBar.cpp
void  ShowViewport(AppState& app);                 // Viewport.cpp: header, tool shelf and zoom buttons over the triangle

// The Window menu needs the list of panels, which lives in Ui.cpp
void PanelMenuItems();
