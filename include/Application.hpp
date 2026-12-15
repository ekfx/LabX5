#pragma once

#include <iostream>
#include <vector>
#include <meta>
#include <random>
#define _USE_MATH_DEFINES
#include <math.h>
#include <utility>

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

#include "Window.hpp"
#include "Keyboard.hpp"
#include "Mouse.hpp"
#include "Log.hpp"
#include "Camera.hpp"
#include "Clock.hpp"

struct InputData {
  Mouse mouse_;
  Keyboard keyboard_;
};

class Application {
private:
  Window window_;
  Clock clock_;
  InputData input_;
  bool close_loop_ = false;
  bool close_app_ = false;

  void Loop();

public:
  Application();
  ~Application();

  bool Run();
  void CloseLoop();
  void CloseApplication();

  float GetAspectRatio();
  GLFWwindow* GetWindow();

  virtual void Initialize() = 0;
  virtual void Input(Keyboard& keyboard, Mouse& mouse, float frametime) = 0;
  virtual void Processing(float frametime) = 0;
  virtual void Rendering() = 0;
  virtual void Release() = 0;
};
