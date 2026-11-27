#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>

#include "Errors.hpp"
#include "Log.hpp"

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

class Window {
private:
  // Window
  GLFWwindow* wnd_;
  int width_;
  int height_;
  float aspect_ratio_;

public:
  Window();
  ~Window();
  Window(const Window&) = delete;
  void operator=(const Window&) = delete;

  // Creation
  void Initialize(int version);
  void Create(const std::string &title, int width, int height, GLFWmonitor* monitor, GLFWwindow* share);
  void Destroy();

  // Utility
  operator GLFWwindow*();
  int GetWidth();
  int GetHeight();
  float GetAspect();
  bool ShouldClose();
  void Refresh();
  void SetIcon(const GLFWimage*& icons, const size_t count);
  void SetTitle(const std::string& str);
};

