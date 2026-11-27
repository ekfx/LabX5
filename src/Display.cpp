#include "Display.hpp"

Display::Display()
{
  constructed = false;
}

void Display::Start(GLFWwindow *wnd)
{
  if (!constructed) {
    IMGUI_CHECKVERSION();
    IMGUI_PTR = ImGui::CreateContext();
    ImGui::SetCurrentContext(IMGUI_PTR);
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(wnd, true);
    ImGui_ImplOpenGL3_Init();
    constructed = true;
  }
}

Display::~Display()
{
  if (constructed) {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
  }
}

void Display::SetDisplay(const std::function<void()> custom_display, int width, int height, int posx, int posy)
{
  if (constructed) {
    hud = custom_display;
    ImGui::SetNextWindowPos(ImVec2(posx, posy), ImGuiCond_Once);
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Once);
  }
}

void Display::Run()
{
  if (constructed) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    hud();
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  }
}
