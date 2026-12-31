# UI Triangle

#### Works in Cmake window and linux both . 

![This is how it will look |700](Resources/pic/main.png)

The Blender-style interface of the engine on its own, with one OpenGL triangle to try it on.

- **Run it:** double-click `UiTriangle.exe` (keep `Resources` next to it).
- **Change it:** open this folder in Visual Studio (File > Open > Folder), pick `UiTriangle.exe` next to the
  green button and press F5. Start with `src/ui/MyPanel.cpp`.
- **Guide:** `ui-triangle-guide.pdf`

```
src/AppState.h      every value the interface can change
src/Triangle.cpp    all the OpenGL: reads AppState, draws
src/main.cpp        the window and the loop
src/ui/             the interface, one file per panel
third_party/        Dear ImGui, GLFW, glad (unchanged)
```

Linux: `sudo apt install xorg-dev cmake g++`, then `cmake -S . -B build && cmake --build build`.
