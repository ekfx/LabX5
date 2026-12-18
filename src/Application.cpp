#include "Application.hpp"

/////////////////////////////////////////////////////////////////////
/// Callbacks

inline void CursorPositionCallback(GLFWwindow* wnd, double x, double y) {
  auto* input = static_cast<InputData*>(glfwGetWindowUserPointer(wnd));
  input->mouse_.SetPosition(x, y);
}

inline void CursorButtonsCallback(GLFWwindow* wnd, int button, int action, int mods) {
  auto* input = static_cast<InputData*>(glfwGetWindowUserPointer(wnd));
  if (action == GLFW_PRESS || action == GLFW_REPEAT) {
    input->mouse_.SetButton(button, true);
  }
  else {
    input->mouse_.SetButton(button, false);
  }
}

inline void KeyboardCallback(GLFWwindow* wnd, int key, int scancode, int action, int mods) {
  auto* input = static_cast<InputData*>(glfwGetWindowUserPointer(wnd));
  if (action == GLFW_PRESS || action == GLFW_REPEAT) {
    input->keyboard_.SetKey(key, true);
  } else {
    input->keyboard_.SetKey(key, false); 
  }
}

/////////////////////////////////////////////////////////////////////
/// Definitions

Application::Application() {
  window_.Initialize(460);
  glfwWindowHint(GLFW_SAMPLES, 4);
  window_.Create("Window", 1920, 1080, nullptr, nullptr);
  glfwSetCursorPosCallback(window_, CursorPositionCallback);
  glfwSetMouseButtonCallback(window_, CursorButtonsCallback);
  glfwSetKeyCallback(window_, KeyboardCallback);
  glfwSetWindowUserPointer(window_, &input_);

};

Application::~Application() {
  window_.Destroy();
};

void Application::Loop() {
  clock_.Run();
  if (clock_.Tick(1.5f)) window_.SetTitle(std::string("FPS: " + std::to_string(clock_.FPS()) + " | MS: " + std::to_string(clock_.Frametime())));
  window_.Refresh();
}

bool Application::Run() {
  Initialize();
  while (!window_.ShouldClose()) {
    Input(input_.keyboard_, input_.mouse_, clock_.Frametime());
    Processing(clock_.Frametime());
    Rendering();

    Loop();

    if (close_loop_ || close_app_) {
      break;
    }
  }
  Release();

  return !close_app_;
}

float Application::GetAspectRatio() {
  return window_.GetAspect();
}

GLFWwindow* Application::GetWindow() {
  return window_;
}

void Application::CloseLoop() {
  close_loop_ = true;
}

void Application::CloseApplication() {
  close_app_ = true;
}
