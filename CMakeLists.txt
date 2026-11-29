cmake_minimum_required(VERSION 3.15)
project(LabX4 VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(OpenGL REQUIRED)
find_package(Threads REQUIRED)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)
find_package(assimp REQUIRED)

add_library(glad STATIC third_party/src/glad.c)
target_include_directories(glad PUBLIC third_party/include)

add_library(imgui STATIC
    third_party/src/imgui/imgui.cpp
    third_party/src/imgui/imgui_draw.cpp
    third_party/src/imgui/imgui_widgets.cpp
    third_party/src/imgui/imgui_tables.cpp
    third_party/src/imgui/imgui_demo.cpp
    third_party/src/imgui/imgui_impl_glfw.cpp
    third_party/src/imgui/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
    third_party/include
    third_party/include/imgui
)

add_executable(${PROJECT_NAME}
  src/Application.cpp
  src/Camera.cpp
  src/Clock.cpp
  src/Display.cpp
  src/Image.cpp
  src/Keyboard.cpp
  src/LabX5.cpp
  src/Main.cpp
  src/Mouse.cpp
  src/ShaderProgram.cpp
  src/Texture.cpp
  src/Window.cpp
)

target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -O2
    -fno-exceptions
    -freflection
)

target_include_directories(${PROJECT_NAME} PRIVATE BEFORE
    include
    third_party/include
    third_party/include/imgui
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    glad
    imgui
    glfw
    opengl32
    gdi32
    winmm
)

if(WIN32)
  target_link_options(${PROJECT_NAME} PRIVATE
        -static -static-libgcc -static-libstdc++
    )
endif()
