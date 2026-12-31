cmake_minimum_required(VERSION 3.20)
project(UiTriangle LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# GLFW opens the window. It is built from source, so any Visual Studio version works.
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND  OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/glfw)
find_package(OpenGL REQUIRED)

# Every .cpp in src/ and src/ui/ is found by itself, also a new one, the next time you build.
file(GLOB APP_SOURCES CONFIGURE_DEPENDS src/*.cpp src/ui/*.cpp)

add_library(Libraries STATIC
    third_party/glad/glad.c
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_demo.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/backends/imgui_impl_glfw.cpp
    third_party/imgui/backends/imgui_impl_opengl3.cpp)
target_include_directories(Libraries PUBLIC third_party/glad third_party/imgui third_party/imgui/backends)
target_link_libraries(Libraries PUBLIC glfw OpenGL::GL ${CMAKE_DL_LIBS})

add_executable(UiTriangle WIN32 ${APP_SOURCES})
target_include_directories(UiTriangle PRIVATE src src/ui)
target_link_libraries(UiTriangle PRIVATE Libraries)
if(MSVC)
    target_compile_options(UiTriangle PRIVATE /utf-8)
    target_link_options(UiTriangle PRIVATE /ENTRY:mainCRTStartup) # a normal main(), without a console window
endif()

# The program looks for Resources next to itself
add_custom_command(TARGET UiTriangle POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/Resources" "$<TARGET_FILE_DIR:UiTriangle>/Resources")
set_property(TARGET UiTriangle PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:UiTriangle>")
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT UiTriangle)
