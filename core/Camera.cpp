#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

Camera::Camera()
{
    SetOrthographic(16.0f / 9.0f, 5.0f);
}

Camera::Camera(float aspect, float orthoSize)
{
    SetOrthographic(aspect, orthoSize);
}

void Camera::SetOrthographic(float aspect, float orthoSize)
{
    AspectRatio = aspect;
    OrthoSize = orthoSize;
    UpdateMatrices();
}

void Camera::SetAspectRatio(float aspect)
{
    AspectRatio = aspect;
    UpdateMatrices();
}

void Camera::SetPosition(const glm::vec2& pos)
{
    Position = pos;
    UpdateMatrices();
}

void Camera::SetZoom(float zoom)
{
    Zoom = std::clamp(zoom, minZoom, maxZoom);
    UpdateMatrices();
}

void Camera::UpdateMatrices()
{
    float halfWidth = AspectRatio * (OrthoSize / Zoom);
    float halfHeight = OrthoSize / Zoom;

    // Orthographic projection matrix
    projection = glm::ortho(-halfWidth, halfWidth, -halfHeight, halfHeight, -100.0f, 100.0f);

    // View matrix: translation to -Position, then rotation around Z
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(Position, 0.0f)) *
                          glm::rotate(glm::mat4(1.0f), glm::radians(Rotation), glm::vec3(0.0f, 0.0f, 1.0f));

    view = glm::inverse(transform);
}

glm::mat4 Camera::GetViewMatrix() const
{
    return view;
}

glm::mat4 Camera::GetProjection() const
{
    return projection;
}

glm::mat4 Camera::GetViewProjectionMatrix() const
{
    return projection * view;
}

void Camera::ProcessKeyboard(GLFWwindow* window, float dt)
{
    // Adjust velocity so panning feels consistent regardless of current zoom level
    float velocity = (moveSpeed / Zoom) * dt;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        Position.y += velocity;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        Position.y -= velocity;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        Position.x -= velocity;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        Position.x += velocity;

    // Optional keyboard zoom controls
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        SetZoom(Zoom * (1.0f + zoomSpeed * dt * 3.0f));
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        SetZoom(Zoom * (1.0f - zoomSpeed * dt * 3.0f));

    UpdateMatrices();
}

void Camera::ProcessMousePan(const glm::vec2& delta)
{
    // Convert pixel delta to world units based on visible ortho bounds
    float worldPerPixelX = (2.0f * AspectRatio * (OrthoSize / Zoom));
    float worldPerPixelY = (2.0f * (OrthoSize / Zoom));

    // Dragging mouse moves camera in opposite direction (canvas drag feeling)
    Position.x -= delta.x * (worldPerPixelX / 1000.0f);
    Position.y += delta.y * (worldPerPixelY / 1000.0f);

    UpdateMatrices();
}

void Camera::ProcessMouseScroll(float yoffset)
{
    if (yoffset > 0.0f)
        SetZoom(Zoom * 1.15f);
    else if (yoffset < 0.0f)
        SetZoom(Zoom / 1.15f);
}

glm::vec2 Camera::ScreenToWorld(const glm::vec2& screenPos, int screenW, int screenH) const
{
    if (screenW <= 0 || screenH <= 0) return Position;

    float ndcX = (2.0f * screenPos.x / (float)screenW) - 1.0f;
    float ndcY = 1.0f - (2.0f * screenPos.y / (float)screenH); // Invert Y for screen coords

    glm::mat4 invVP = glm::inverse(projection * view);
    glm::vec4 worldPos = invVP * glm::vec4(ndcX, ndcY, 0.0f, 1.0f);

    return glm::vec2(worldPos.x, worldPos.y);
}

void Camera::SetProjection(float /*fov*/, float aspect, float /*near*/, float /*far*/)
{
    SetOrthographic(aspect, OrthoSize);
}