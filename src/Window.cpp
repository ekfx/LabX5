#include "Window.hpp"

Window::Window() {
  wnd_ = nullptr;
  width_ = height_ = aspect_ratio_ = 0;
}

Window::~Window() {

}

void Window::Initialize(int version) {
  int major_version = version/100;
  int minor_version = (version - (major_version * 100)) / 10;

  if (glfwInit() == GLFW_TRUE) {
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, major_version);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minor_version);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

  } else {
    Log::err(ERR::FAILED_INITIALIZE_WINDOW);
  }
};

void Window::Create(const std::string &title, int width, int height, GLFWmonitor* monitor, GLFWwindow* share) {
  wnd_ = glfwCreateWindow(width, height, title.c_str(), monitor, share);
  width_ = width;
  height_ = height;
  aspect_ratio_ = width_ / height_;

  if (wnd_ == nullptr) {
    Log::err(ERR::FAILED_CREATE_WINDOW);
  } else {
    glfwMakeContextCurrent(wnd_);
    glfwSetFramebufferSizeCallback(wnd_, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
      Log::err(ERR::FAILED_LOAD_GL_LOADER);
    }
  }
}

void Window::Destroy() {
  glfwTerminate();
}

Window::operator GLFWwindow *() {
  return wnd_;
}

int Window::GetWidth(){
  glfwGetWindowSize(wnd_, &width_, &height_);
  return width_;
}

int Window::GetHeight() {
  glfwGetWindowSize(wnd_, &width_, &height_);
  return height_; 
}

float Window::GetAspect() {
  glfwGetWindowSize(wnd_, &width_, &height_);
  aspect_ratio_ = (float)width_ / (float)height_;
  return aspect_ratio_;  
}

bool Window::ShouldClose() {
  return glfwWindowShouldClose(wnd_);
}

void Window::Refresh() {
  glfwPollEvents();
  glfwSwapBuffers(wnd_);
}

void Window::SetTitle(const std::string& str) {
  glfwSetWindowTitle(wnd_,str.c_str());
}

void Window::SetIcon(const GLFWimage*& icons, size_t count) {
  glfwSetWindowIcon(wnd_, count, icons);
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
  glViewport(0, 0, width, height);
}
