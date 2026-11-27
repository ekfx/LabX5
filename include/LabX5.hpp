#pragma once

#include "Application.hpp"

#include "Display.hpp"
#include "Texture.hpp"
#include "Image.hpp"
#include "Primitives.hpp"
#include "GL/Buffer.hpp"
#include "GL/Shader.hpp"
#include "Camera.hpp"

struct LabX5 : public Application {
  Camera                  c_global;
  GL::Shader              s_global;
  GL::VertexArrayObject   a_global;
  GL::VertexBufferObject  b_global;
  GL::Constant<glm::mat4> u_model;
  GL::Constant<glm::mat4> u_view;
  GL::Constant<glm::mat4> u_projection;
  GL::Constant<int>       u_texture_slot;

  Camera                  c_player;
  GL::Texture             t_floor;

  void InitShaders();
  void InitBuffers();
  void InitTextures();
  void InitCardData();
  void InitData();

  void Initialize() override;
  void Input(Keyboard& keyboard, Mouse& mouse, float frametime) override;
  void Processing(float frametime) override;
  void Rendering() override;
  void Release() override;
};
