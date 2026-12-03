#pragma once

#include "Application.hpp"

#include "Display.hpp"
#include "Texture.hpp"
#include "Image.hpp"
#include "Primitives.hpp"
#include "GL/Buffer.hpp"
#include "GL/Shader.hpp"
#include "Camera.hpp"

/*
  * i_ index
  * s_ shader
  * b_ vertex buffer
  * a_ array buffer
  * e_ element array buffer
  * v_ vertices
  * t_ texture
  * p_ positions
*/

// world
constexpr float FLOOR_HEIGHT = 0.0f;
constexpr float GRAVITY = 9.18f;

// player
constexpr float JUMP_MARGIN = 0.5f;
constexpr float JUMP_POWER = 5.0f;
constexpr float PLAYER_HEIGHT = 1.5f;

struct Body {
  glm::vec3 head, foot;
};

struct LabX5 : public Application {
  Camera                  c_global;
  GL::Shader              s_global;

  GL::VertexArrayObject   a_cube;
  GL::VertexBufferObject  b_cube;
  GL::VertexArrayObject   a_flat;
  GL::VertexBufferObject  b_flat;
  GL::Buffer              e_flat;

  GL::Constant<glm::mat4> u_model;
  GL::Constant<glm::mat4> u_view;
  GL::Constant<glm::mat4> u_projection;
  GL::Constant<int>       u_texture_slot;

  Camera                  c_player;
  bool                    playing;
  float                   player_speed = 3.5f;
  Body                    player;

  bool                    viewing;
  GL::Texture             t_floor;

  std::vector<glm::vec3>  p_floor;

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
