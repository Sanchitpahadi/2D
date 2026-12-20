
cmake_minimum_required(VERSION 3.16)

cmake_policy(SET CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

project(Game LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# Find OpenGL
find_package(OpenGL REQUIRED)

# Find GLFW headers and library
find_path(GLFW_INCLUDE_DIR
    NAMES GLFW/glfw3.h
    PATHS
        "${CMAKE_SOURCE_DIR}/dev"
    NO_DEFAULT_PATH
)

find_library(GLFW_LIBRARY
    NAMES glfw3 glfw
    PATHS
        "${CMAKE_SOURCE_DIR}/dev/lib"
        "${CMAKE_SOURCE_DIR}/dev/lib-vc2026"
    NO_DEFAULT_PATH
)

if(NOT GLFW_INCLUDE_DIR OR NOT GLFW_LIBRARY)
    message(FATAL_ERROR "GLFW headers or library not found. Check your dev folder.")
endif()

# Create GLFW imported target
add_library(glfw UNKNOWN IMPORTED)

set_target_properties(glfw PROPERTIES
    IMPORTED_LOCATION "${GLFW_LIBRARY}"
    INTERFACE_INCLUDE_DIRECTORIES "${GLFW_INCLUDE_DIR}"
)
include_directories(
    ${CMAKE_SOURCE_DIR}/dev
    ${CMAKE_SOURCE_DIR}/dev/Glad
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
# Link dependencies
target_link_libraries(cpp PRIVATE
    OpenGL::GL
    glfw
)

# Copy shader and texture folders beside the executable
add_custom_command(TARGET cpp POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Resources"
        "$<TARGET_FILE_DIR:cpp>/Resources"
)

# Set Visual Studio working directory
set_property(TARGET cpp PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:cpp>"
)