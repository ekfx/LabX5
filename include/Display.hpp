#pragma once

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>
#include <string>

#include <functional>

class Display
{
private:
  ImGuiContext *IMGUI_PTR = nullptr;
  std::function<void()> hud;
  bool constructed;

public:
  Display();
  ~Display();

  void Start(GLFWwindow* wnd);
  void SetDisplay(const std::function<void()> custom_display, int width, int height, int posx, int posy);
  void Run();
};
