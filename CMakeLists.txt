cmake_minimum_required(VERSION 3.10)
project(Game)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
endif()

include_directories(
    ${CMAKE_SOURCE_DIR}/dev
    ${CMAKE_SOURCE_DIR}/core
    ${CMAKE_SOURCE_DIR}/assets
    ${CMAKE_SOURCE_DIR}/imgui
    ${CMAKE_SOURCE_DIR}/imgui/backends
    ${CMAKE_SOURCE_DIR}/ui
    ${CMAKE_SOURCE_DIR}/ui/panel
    ${CMAKE_SOURCE_DIR}/renderer
    ${CMAKE_SOURCE_DIR}/renderer/include
    ${CMAKE_SOURCE_DIR}/feature
    ${CMAKE_SOURCE_DIR}/physics
    ${CMAKE_SOURCE_DIR}/physics/Component
    ${CMAKE_SOURCE_DIR}/scene
    ${CMAKE_SOURCE_DIR}/src
)

set(SOURCES
    imgui/imgui.cpp
    imgui/imgui_draw.cpp
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/backends/imgui_impl_glfw.cpp
    imgui/backends/imgui_impl_opengl3.cpp

    core/glad.c
    core/Window.cpp
    core/Camera.cpp
    core/Input.cpp

    assets/AssetManager.cpp
    assets/FileBrowser.cpp

    renderer/Texture.cpp
    renderer/VertexArray.cpp
    renderer/VertexBuffer.cpp
    renderer/VertexBufferLayout.cpp
    renderer/TextRenderer.cpp
    renderer/Renderer.cpp
    renderer/Mesh.cpp

    ui/SceneSerializer.cpp
    ui/panel/DockspacePanel.cpp
    ui/panel/HierarchyPanel.cpp
    ui/panel/InspectorPanel.cpp
    ui/panel/StatsPanel.cpp
    ui/panel/ToolbarPanel.cpp
    ui/panel/BodiesPanel.cpp
    ui/panel/AssetPanel.cpp

    physics/PhysicsSystem.cpp
    physics/CollisionSystem.cpp

    src/Engine.cpp
    src/main.cpp
)

add_executable(cpp ${SOURCES})

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG QUIET)
if(NOT TARGET glfw)
    find_package(glfw3 REQUIRED)
endif()

target_link_libraries(cpp
    OpenGL::GL
    glfw
)

if(UNIX AND NOT APPLE)
    target_link_libraries(cpp dl)
endif()

add_custom_command(TARGET cpp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/Resources
        $<TARGET_FILE_DIR:cpp>/Resources
)