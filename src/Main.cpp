#include <random>

#include "Window.hpp"
#include "GL/Shader.hpp"
#include "GL/Buffer.hpp"
#include "Primitives.hpp"
#include "Camera.hpp"

#include "data/game_data.hpp"

int main(int argc, char* argv[]) {
  float CAMERA_DISTANCE = 50.0f;
  size_t COUNT_PARTICLES = 1000;
  float PARTICLE_INTERVAL = 0.5f;
  
  if (argc >= 4) {
    CAMERA_DISTANCE = std::stof(argv[1]);
    COUNT_PARTICLES = std::stof(argv[2]);
    PARTICLE_INTERVAL = std::stof(argv[3]);
  }

  // creates RAM data
  hot_data particles(COUNT_PARTICLES);
  std::random_device rd{};
  std::mt19937 mt{rd()};
  std::uniform_real_distribution<float> x(PARTICLE_INTERVAL, -PARTICLE_INTERVAL);
  std::uniform_real_distribution<float> y(PARTICLE_INTERVAL, -PARTICLE_INTERVAL);
  std::uniform_real_distribution<float> z(PARTICLE_INTERVAL, -PARTICLE_INTERVAL);
  for (size_t i = 0; i < particles.size(); i++) {
    particles.get_entity_array()[i].position = glm::vec3(-0.5f, 0.0f, -3.0f);
    particles.get_entity_array()[i].direction = glm::vec3(x(mt), y(mt), z(mt));
    particles.get_generic_array()[i].slider = y(mt);
    
    particles.get_visual_array()[i].model = glm::mat4(1.0f);
    particles.get_visual_array()[i].model = glm::rotate(particles.get_visual_array()[i].model, particles.get_generic_array()[i].slider, glm::vec3(sin((float)glfwGetTime()), cos((float)glfwGetTime()), tan(sin((float)glfwGetTime()))));
  }

  // creates window
  Window window;
  window.Initialize(460);
  glfwWindowHint(GLFW_SAMPLES, 4);
  window.Create("Particles", 1920, 1080, nullptr, nullptr);

  // creates buffers
  GL::VertexBufferObject vbo;
  GL::VertexArrayObject vao;
  vao.Bind();
    vbo.Bind();
    vbo.Data(sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
    vbo.Pointer(3, 0);
    vbo.Pointer(3, 3);
    vbo.Pointer(2, 6);
  vao.Unbind();
    vbo.Unbind();

  // creates the SSBO
  GL::Buffer ssbo(GL_SHADER_STORAGE_BUFFER);
  ssbo.Bind();
    ssbo.Data(sizeof(hot_data::visual_data) * particles.size(), particles.get_visual_data(), GL_DYNAMIC_DRAW);
    ssbo.BindBase(0);
  ssbo.Unbind();

  std::cout << "sizeof(hot_data::visual_data) -> " << sizeof(hot_data::visual_data) << std::endl;
  std::cout << "particles.size() -> " << particles.size() << std::endl;
  std::cout << "sizeof(hot_data::visual_data) * particles.size() -> " << sizeof(hot_data::visual_data) * particles.size() << std::endl;
  std::cout << "alignof(hot_data::generic_data) -> " << alignof(hot_data::generic_data) << std::endl;
  std::cout << "alignof(hot_data::entity_data) -> " << alignof(hot_data::entity_data) << std::endl;
  std::cout << "alignof(hot_data::visual_data) -> " << alignof(hot_data::visual_data) << std::endl;

  GL::Shader shader;
  {
    GL::ShaderObject fragmentShader(GL_FRAGMENT_SHADER, "shaders/particles_frag.glsl");
    if (fragmentShader.Log() != ERR::SUCCESS) Log::errf(fragmentShader.Log(), fragmentShader.Info());

    GL::ShaderObject vertexShader(GL_VERTEX_SHADER, "shaders/particles_vert.glsl");
    if (vertexShader.Log() != ERR::SUCCESS) Log::errf(vertexShader.Log(), vertexShader.Info());

    shader.Attach(fragmentShader);
    shader.Attach(vertexShader);
    auto err = shader.Link();
    if (err != ERR::SUCCESS) Log::errf(err, shader.Info());
    shader.Detach(fragmentShader);
    shader.Detach(vertexShader);
  }

  Camera camera;
  camera.GetPosition() = glm::vec3(CAMERA_DISTANCE, 0.0f, 0.0f);
  camera.GetDirection() = glm::vec3(0.0f) - camera.GetPosition();

  GL::Uniform<glm::mat4> view("view"), projection("projection");
  shader.GetUniform(view);
  shader.GetUniform(projection);

  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  glEnable(GL_DEPTH_TEST);
  while(!window.ShouldClose()) {
    glClear(GL_COLOR_BUFFER_BIT);
    glClear(GL_DEPTH_BUFFER_BIT);

    camera.Update(window.GetAspect());

    ssbo.Bind();
    vao.Bind();
    shader.Use();

    // updates RAM data
    for (size_t i = 0; i < particles.size(); i++) {
      particles.get_entity_array()[i].direction *= 0.999f;

      particles.get_visual_array()[i].model = glm::translate(particles.get_visual_array()[i].model, particles.get_entity_array()[i].direction);
      particles.get_visual_array()[i].model = glm::rotate(particles.get_visual_array()[i].model, particles.get_generic_array()[i].slider * 0.01f, glm::vec3(0.5f, 0.1f, 0.3f));
    }

    // updates VRAM data
    glBufferSubData(ssbo.GetTarget(), 0, sizeof(hot_data::visual_data) * particles.size(), particles.get_visual_data());
    glDrawArraysInstanced(GL_TRIANGLES, 0, 36, particles.size());

    view = camera.GetView();
    projection = camera.GetProjection();

    shader.SetUniform(view);
    shader.SetUniform(projection);
    window.Refresh();
  }

  window.Destroy();


}


