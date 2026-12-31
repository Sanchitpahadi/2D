#include "Triangle.h"
#include <Glad/glad.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

namespace
{
constexpr float kPi = 3.14159265f;

struct Vertex { float x, y, r, g, b, a; };
struct Point  { float x, y; };

const char* kVertexShader = R"(#version 330 core
layout(location = 0) in vec2 position;
layout(location = 1) in vec4 color;
uniform vec2 viewCenter;
uniform vec2 viewScale;
out vec4 vertexColor;
void main()
{
    gl_Position = vec4((position - viewCenter) * viewScale, 0.0, 1.0);
    vertexColor = color;
})";

const char* kFragmentShader = R"(#version 330 core
in vec4 vertexColor;
out vec4 pixelColor;
void main()
{
    pixelColor = vertexColor;
})";

GLuint g_Program = 0, g_VertexArray = 0, g_Buffer = 0;

GLuint Compile(GLenum type, const char* source)
{
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::fprintf(stderr, "Shader error: %s\n", log);
    }
    return shader;
}

Vertex V(Point p, Color c, float a = 1.0f) { return { p.x, p.y, c.r, c.g, c.b, a }; }

// Send the vertices to the graphics card and draw them
void Submit(GLenum mode, const std::vector<Vertex>& vertices)
{
    if (vertices.empty()) return;
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STREAM_DRAW);
    glDrawArrays(mode, 0, (GLsizei)vertices.size());
}

void AddDisc(std::vector<Vertex>& out, Point c, float radius, Color color)
{
    const int n = 24;
    for (int i = 0; i < n; ++i) {
        const float a = 2.0f * kPi * i / n, b = 2.0f * kPi * (i + 1) / n;
        out.push_back(V(c, color));
        out.push_back(V({ c.x + std::cos(a) * radius, c.y + std::sin(a) * radius }, color));
        out.push_back(V({ c.x + std::cos(b) * radius, c.y + std::sin(b) * radius }, color));
    }
}

// A line with a thickness is a thin rectangle, so two triangles
void AddThickLine(std::vector<Vertex>& out, Point p, Point q, float width, Color color)
{
    const float dx = q.x - p.x, dy = q.y - p.y;
    const float length = std::sqrt(dx * dx + dy * dy);
    if (length < 1e-6f) return;
    const float nx = -dy / length * width * 0.5f, ny = dx / length * width * 0.5f;
    const Vertex a = V({ p.x + nx, p.y + ny }, color), b = V({ p.x - nx, p.y - ny }, color);
    const Vertex c = V({ q.x - nx, q.y - ny }, color), d = V({ q.x + nx, q.y + ny }, color);
    out.insert(out.end(), { a, b, c, a, c, d });
}

// Where one corner ends up: motion and scale first, then rotation, then location
Point Place(const Corner& corner, const TriangleSettings& t, const MotionSettings& m)
{
    const float length   = (float)std::max(1, m.last - m.first);
    const float progress = (m.frame - m.first) / length;              // 0 on the first frame, 1 on the last
    const float wave     = std::sin(progress * 2.0f * kPi);
    const float size     = 1.0f + m.pulse * wave;
    const float angle    = (t.rotation + 360.0f * m.turns * progress) * kPi / 180.0f;

    const float x = corner.x * t.scaleX * size, y = corner.y * t.scaleY * size;
    return { x * std::cos(angle) - y * std::sin(angle) + t.x + m.sway * wave,
             x * std::sin(angle) + y * std::cos(angle) + t.y };
}

std::vector<Vertex> GridLines(const ViewSettings& view, float halfWidth, float halfHeight)
{
    std::vector<Vertex> lines;
    float step = std::max(view.gridStep, 0.01f);
    while (halfWidth / step > 200.0f) step *= 2.0f;                   // zoomed far out: fewer lines
    const float left = view.x - halfWidth, right = view.x + halfWidth;
    const float low  = view.y - halfHeight, high = view.y + halfHeight;
    for (int i = (int)std::ceil(left / step); i * step <= right; ++i) {
        const Color c = i == 0 ? Color{ 0.45f, 0.60f, 0.15f } : view.gridColor;  // green Y axis
        lines.push_back(V({ i * step, low }, c));
        lines.push_back(V({ i * step, high }, c));
    }
    for (int i = (int)std::ceil(low / step); i * step <= high; ++i) {
        const Color c = i == 0 ? Color{ 0.65f, 0.20f, 0.27f } : view.gridColor;  // red X axis
        lines.push_back(V({ left, i * step }, c));
        lines.push_back(V({ right, i * step }, c));
    }
    return lines;
}
} // namespace

bool Triangle::Init()
{
    const GLuint vs = Compile(GL_VERTEX_SHADER, kVertexShader);
    const GLuint fs = Compile(GL_FRAGMENT_SHADER, kFragmentShader);
    g_Program = glCreateProgram();
    glAttachShader(g_Program, vs);
    glAttachShader(g_Program, fs);
    glLinkProgram(g_Program);
    glDeleteShader(vs);
    glDeleteShader(fs);
    GLint ok = 0;
    glGetProgramiv(g_Program, GL_LINK_STATUS, &ok);

    glGenVertexArrays(1, &g_VertexArray);
    glGenBuffers(1, &g_Buffer);
    glBindVertexArray(g_VertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, g_Buffer);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    return ok != 0;
}

void Triangle::Draw(const AppState& app, int windowHeight, float pixelRatio)
{
    const TriangleSettings& t = app.triangle;
    const ViewSettings&     v = app.view;

    // Draw only inside the free space between the panels. OpenGL counts from the bottom, ImGui from the top.
    const int x = (int)(app.viewport.x * pixelRatio);
    const int y = (int)((windowHeight - app.viewport.y - app.viewport.h) * pixelRatio);
    const int w = std::max(1, (int)(app.viewport.w * pixelRatio));
    const int h = std::max(1, (int)(app.viewport.h * pixelRatio));
    glViewport(x, y, w, h);
    glScissor(x, y, w, h);
    glEnable(GL_SCISSOR_TEST);
    glClearColor(v.background.r, v.background.g, v.background.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // At zoom 1 the viewport is 4 units high
    const float halfHeight = 2.0f / std::max(v.zoom, 0.01f);
    const float halfWidth  = halfHeight * w / h;
    const float pixel      = 2.0f * halfHeight / app.viewport.h;      // size of one pixel in units

    glUseProgram(g_Program);
    glUniform2f(glGetUniformLocation(g_Program, "viewCenter"), v.x, v.y);
    glUniform2f(glGetUniformLocation(g_Program, "viewScale"), 1.0f / halfWidth, 1.0f / halfHeight);
    glBindVertexArray(g_VertexArray);
    glBindBuffer(GL_ARRAY_BUFFER, g_Buffer);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    if (v.grid) Submit(GL_LINES, GridLines(v, halfWidth, halfHeight));

    if (t.visible) {
        Point p[3];
        for (int i = 0; i < 3; ++i) p[i] = Place(t.corners[i], t, app.motion);

        // The triangle: three vertices 
        if (t.fill) {
            std::vector<Vertex> triangle;
            for (int i = 0; i < 3; ++i) {
                const Color c = t.fillMode == FillMode::OneColor ? t.color : t.corners[i].color;
                triangle.push_back(V(p[i], c, t.opacity));
            }
            Submit(GL_TRIANGLES, triangle);
        }

        std::vector<Vertex> extras;
        if (t.outline) {
            for (int i = 0; i < 3; ++i) {
                AddThickLine(extras, p[i], p[(i + 1) % 3], t.outlineWidth * pixel, t.outlineColor);
                AddDisc(extras, p[i], t.outlineWidth * pixel * 0.5f, t.outlineColor);  // round corners
            }
        }
        if (t.points)
            for (const Point& c : p) AddDisc(extras, c, t.pointSize * pixel * 0.5f, t.pointColor);

        // Mark the corner that is selected in the Outliner
        const int corner = (int)app.selected - (int)Selection::CornerA;
        if (corner >= 0 && corner < 3) {
            AddDisc(extras, p[corner], 9.0f * pixel, { 1.0f, 1.0f, 1.0f });
            AddDisc(extras, p[corner], 6.5f * pixel, t.corners[corner].color);
        }
        Submit(GL_TRIANGLES, extras);
    }
    glDisable(GL_SCISSOR_TEST);
}

void Triangle::Shutdown()
{
    glDeleteBuffers(1, &g_Buffer);
    glDeleteVertexArrays(1, &g_VertexArray);
    glDeleteProgram(g_Program);
}
