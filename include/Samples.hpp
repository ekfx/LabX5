#pragma once

using namespace GL;

struct data {
  glm::mat4 model;
};

inline void sample_ssbo(int width, int height, int x, int z) {
  Window window;
  window.Initialize(460);
  glfwWindowHint(GLFW_SAMPLES, 4);
  window.Create("Shader Storage Buffer Object", width, height, nullptr, nullptr);

  VertexArrayObject  vao;
  VertexBufferObject vbo;
  Buffer             ssbo;

  // sends cube data to gpu
  vao.Bind();
    vbo.Bind();
    vbo.Data(sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
    vbo.Pointer(3, 0);
    vbo.Pointer(3, 3);
    vbo.Pointer(2, 6);
  vao.Unbind();
    vbo.Unbind();

  std::vector<data> buffer;
  // creates a plan in x and z axis
  for (long long i = x * -0.5f; i < x * 0.5f; i++) {
    for (long long j = y * -0.5f; j < y * 0.5f; j++) {
      buffer.push_back({glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3((float)i * 1.1f, 0.0f, (float)j * 1.1f)), glm::vec3(0.1f))});
    }
  }

  std::cout << "buffer size: " << buffer.size() << std::endl;

  ssbo.SetTarget(GL_SHADER_STORAGE_BUFFER);
  ssbo.Bind();
    ssbo.Data(buffer.size() * sizeof(data), &buffer[0], GL_DYNAMIC_DRAW);
    ssbo.BindBase(0);
  ssbo.Unbind();

  size_t buffer_size = buffer.size();
  buffer.clear();

  Shader shader;
  {
    ShaderObject fragmentShader(GL_FRAGMENT_SHADER, "shaders/ssbo_frag.glsl");
    if (fragmentShader.Log() != ERR::SUCCESS) Log::errf(fragmentShader.Log(), fragmentShader.Info());

    ShaderObject vertexShader(GL_VERTEX_SHADER, "shaders/ssbo_vert.glsl");
    if (vertexShader.Log() != ERR::SUCCESS) Log::errf(vertexShader.Log(), vertexShader.Info());

    shader.Attach(fragmentShader);
    shader.Attach(vertexShader);
    auto err = shader.Link();
    if (err != ERR::SUCCESS) Log::errf(err, shader.Info());
    shader.Detach(fragmentShader);
    shader.Detach(vertexShader);
  }

  Camera camera;
  double xpos, ypos;

  GL::Uniform<glm::mat4> model, view, projection;
  shader.GetUniform(model);
  shader.GetUniform(view);
  shader.GetUniform(projection);

  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  glEnable(GL_DEPTH_TEST);
  while(!window.ShouldClose()) {
    glfwGetCursorPos(window, &xpos, &ypos);
    camera.InCursor(xpos, ypos);
    if (glfwGetKey(window, GLFW_KEY_W)) camera.InMove(FORWARD, 0.016f);
    if (glfwGetKey(window, GLFW_KEY_A)) camera.InMove(LEFT, 0.016f);
    if (glfwGetKey(window, GLFW_KEY_S)) camera.InMove(BACKWARD, 0.016f);
    if (glfwGetKey(window, GLFW_KEY_D)) camera.InMove(RIGHT, 0.016f);
    camera.Update(window.GetAspect());

    glClear(GL_COLOR_BUFFER_BIT);
    glClear(GL_DEPTH_BUFFER_BIT);

    vao.Bind();
    shader.Use();
    ssbo.Bind();

    model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, (float)sin(glfwGetTime()) * 2.0f));
    view = camera.GetView();
    projection = camera.GetProjection();

    shader.SetUniform(model);
    shader.SetUniform(view);
    shader.SetUniform(projection);

    //glDrawArrays(GL_TRIANGLES, 0, 36);
    glDrawArraysInstanced(GL_TRIANGLES, 0, 36, buffer_size);

    window.Refresh();
  }

  window.Destroy();
}
