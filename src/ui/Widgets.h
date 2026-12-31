#pragma once
#include "AppState.h"
#include "imgui.h"

// Ready-made rows for panels: a right-aligned label and a field.
// Every function returns true on the frame the user changes the value.
namespace Widgets
{
    bool Section(const char* title);                                                      // folding header
    void Label(const char* text);                                                         // the next widget fills the rest
    bool Number(const char* label, float* value, float speed, float min, float max, const char* format = "%.3f");
    bool Whole(const char* label, int* value, int min, int max);
    bool Slider(const char* label, float* value, float min, float max, const char* format = "%.2f");
    bool Check(const char* label, bool* value, const char* text);
    bool Choice(const char* label, int* value, const char* itemsSeparatedByZeros);        // "One\0Two\0"
    bool ColorField(const char* label, Color* value);

    // Writes the name of the source file over the current window when Help > Show File Names is on
    void FileName(const char* file);
    extern bool showFileNames;
}
