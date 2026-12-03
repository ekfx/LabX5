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

template<class T>
concept O3D = requires (T t) {
  {t.pos};
  {t.size};
};

// player
constexpr float JUMP_MARGIN = 0.1f;
constexpr float JUMP_INTERVAL = 0.25f;
constexpr float JUMP_INCREMENT = 0.5f;
constexpr float PLAYER_HEIGHT = 1.5f;
constexpr float PLAYER_ARM = 0.3f;
constexpr float PLAYER_FASTER = 4.0f;
constexpr float PLAYER_DEFAULT = 2.0f;

// Bullets
constexpr size_t MAX_BULLETS = 1024;
constexpr float BULLET_SPEED = 30.0f;
constexpr float FIRE_INTERVAL = 0.05f;

// global settings
constexpr long long WALL1 = -40;
constexpr long long WALL2 = 50;
constexpr float FLOOR_HEIGHT = 0.0f;
constexpr float GRAVITY = 9.18f;

struct Body {
  glm::vec3 head, foot;
};

struct Bullet {
  glm::vec3 pos, dir, size = glm::vec3(0.5f * 0.25f);
  bool active;
  Bullet() {
    active = false;
  }
  Bullet(bool activated) {
    active = activated;
  }
  Bullet(const glm::vec3& pos_, const glm::vec3& dir_, const glm::vec3& size_, bool activated) {
    pos = pos_;
    dir = dir_;
    size = size_;
    active = activated;
  }
};

struct obj3d {
  glm::vec3 pos;
  glm::vec3 size;
  glm::vec3 dir;
  obj3d(glm::vec3 position_, glm::vec3 size_, glm::vec3 dir_) : pos(position_), size(size_), dir(dir_) {}
  obj3d() {}
};

template<O3D T1, O3D T2>
inline bool isEqualPadding(T1 a, T2 b) {
 return ((((a.pos.x + a.size.x) >= (b.pos.x - b.size.x)) &&
         ((a.pos.y + a.size.y) >= (b.pos.y - b.size.y)) &&
         ((a.pos.z + a.size.z) >= (b.pos.z - b.size.z))) &&
         (((a.pos.x - a.size.x) <= (b.pos.x + b.size.x)) &&
         ((a.pos.y - a.size.y) <= (b.pos.y + b.size.y)) &&
         ((a.pos.z - a.size.z) <= (b.pos.z + b.size.z))));
}

struct LabX5 : public Application {
  //////////////////////////////////////
  /// START GRAPHICS DATA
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
  GL::Texture             t_floor;

  /// END GRAPHICS DATA
  //////////////////////////////////////


  // ---


  //////////////////////////////////////
  /// START GAME DATA
  // Espectator
  bool                    viewing;
  Camera                  c_global;

  // Player
  Camera                  c_player;
  bool                    playing;
  float                   player_speed;
  Body                    player;
  int                     last_jump;
  float                   jump_power;

  // Bullets
  std::vector<Bullet>     Bullets;
  float                   last_fired;
  obj3d                   wall;

  // Environment
  std::vector<glm::vec3>  p_floor;
  /// END GAME DATA
  //////////////////////////////////////


  // ---
  

  //////////////////////////////////////
  /// START METHODS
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
  /// END METHODS
  //////////////////////////////////////
};
