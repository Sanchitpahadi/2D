#pragma once

struct Color { float r, g, b; };

struct Corner
{
    float x, y;
    Color color;
};

enum class FillMode  { OneColor, CornerColors };
enum class Selection { Triangle, CornerA, CornerB, CornerC, Grid, Background };
enum class Tool      { Move, Rotate, Scale, Paint };
enum class Workspace { Layout, Styling };

struct TriangleSettings
{
    bool   visible = true;
    float  x = 0.0f, y = 0.0f;          // location
    float  rotation = 0.0f;             // degrees
    float  scaleX = 1.0f, scaleY = 1.0f;

    Corner corners[3] = {
        {  0.0f,  1.0f,  { 1.00f, 0.20f, 0.32f } },   // A, top
        { -1.0f, -0.75f, { 0.55f, 0.86f, 0.00f } },   // B, left
        {  1.0f, -0.75f, { 0.16f, 0.56f, 1.00f } },   // C, right
    };

    bool     fill     = true;
    FillMode fillMode = FillMode::CornerColors;
    Color    color    = { 0.91f, 0.55f, 0.31f };      // used by FillMode::OneColor
    float    opacity  = 1.0f;

    bool  outline      = true;
    Color outlineColor = { 1.0f, 0.63f, 0.16f };
    float outlineWidth = 3.0f;                        // pixels

    bool  points     = false;
    Color pointColor = { 1.0f, 1.0f, 1.0f };
    float pointSize  = 12.0f;                         // pixels
};

struct ViewSettings
{
    Color background = { 0.24f, 0.24f, 0.24f };
    bool  grid       = true;
    Color gridColor  = { 0.33f, 0.33f, 0.33f };
    float gridStep   = 0.5f;
    float zoom       = 1.0f;
    float x = 0.0f, y = 0.0f;                         // what the middle of the viewport looks at
};

struct MotionSettings
{
    bool  playing = false;
    float frame   = 1.0f;
    int   first = 1, last = 120;
    float fps   = 24.0f;
    float turns = 1.0f;                               // full turns from the first frame to the last
    float pulse = 0.0f;                               // 0.2 = grows and shrinks by 20 %
    float sway  = 0.0f;                               // moves left and right by this much
};

struct UiStyle
{
    Color accent   = { 0.278f, 0.447f, 0.702f };      // pressed buttons, selection
    Color panel    = { 0.188f, 0.188f, 0.188f };      // panel background
    Color field    = { 0.329f, 0.329f, 0.329f };      // buttons and number fields
    Color text     = { 0.902f, 0.902f, 0.902f };
    float fontSize = 14.0f;
    float rounding = 4.0f;
    float spacing  = 4.0f;
};

struct AppState
{
    TriangleSettings triangle;
    ViewSettings     view;
    MotionSettings   motion;
    UiStyle          style;

    // The interface itself
    Selection selected      = Selection::Triangle;
    Tool      tool          = Tool::Move;
    Workspace workspace     = Workspace::Layout;
    bool      showToolShelf = true;
    bool      showFileNames = false;    // Help > Show File Names
    bool      showImGuiDemo = false;
    bool      resetLayout   = false;
    bool      quit          = false;

    // Free space for the triangle, in window coordinates. Ui.cpp sets it every frame.
    struct { float x = 0, y = 0, w = 1, h = 1; } viewport;
};
