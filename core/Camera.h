#pragma once
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

class Camera {
public:
    glm::vec2 Position = glm::vec2(0.0f, 0.0f);
    float Rotation = 0.0f;    // In degrees
    float Zoom = 1.0f;        // 1.0 = default scale. > 1 = zoomed in, < 1 = zoomed out
    float OrthoSize = 5.0f;   // Half-height of the visible world (in units)
    float AspectRatio = 16.0f / 9.0f;

    Camera();
    Camera(float aspect, float orthoSize = 5.0f);

    void SetOrthographic(float aspect, float orthoSize = 5.0f);
    void SetAspectRatio(float aspect);
    void SetPosition(const glm::vec2& pos);
    void SetZoom(float zoom);

    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjection() const;
    glm::mat4 GetViewProjectionMatrix() const;

    // 2D Controls
    void ProcessKeyboard(GLFWwindow* window, float dt);
    void ProcessMousePan(const glm::vec2& delta);
    void ProcessMouseScroll(float yoffset);

    // 2D Screen to World Conversion
    glm::vec2 ScreenToWorld(const glm::vec2& screenPos, int screenW, int screenH) const;

    // Backward compatibility helper
    void SetProjection(float fov, float aspect, float near, float far);

private:
    void UpdateMatrices();

    float moveSpeed = 5.0f;
    float zoomSpeed = 1.0f;
    float minZoom   = 0.05f;
    float maxZoom   = 50.0f;

    glm::mat4 projection{1.0f};
    glm::mat4 view{1.0f};
};