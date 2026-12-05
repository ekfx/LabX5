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

enum ACTORS : uint16_t {
  BULLET,
  OBJECT,
  ENEMY
};

struct StructOfArrays {
  std::vector<glm::vec3> position;
  std::vector<glm::vec3> direction;
  std::vector<glm::vec3> size;
  std::vector<int16_t>   life;
  std::vector<float>     speed;
  std::vector<uint16_t>  type;
  std::vector<bool>      should_render;
  std::vector<bool>      active;  // first verify it, if false, continue.
  
  void resize(int count) {
    position.resize(count);
    direction.resize(count);
    size.resize(count);
    life.resize(count);
    speed.resize(count);
    type.resize(count);
    should_render.resize(count);
    active.resize(count);
  }
};

// Numbers of:
constexpr int NUMBER_OF_ENEMIES = 64;
constexpr int NUMBER_OF_OBJECTS = 64; 
constexpr int NUMBER_OF_BULLETS = 256;
constexpr int NUMBER_OF_TOTAL = NUMBER_OF_ENEMIES + NUMBER_OF_OBJECTS + NUMBER_OF_BULLETS;

// player
constexpr float JUMP_MARGIN = 0.1f;
constexpr float JUMP_INTERVAL = 0.25f;
constexpr float JUMP_INCREMENT = 0.5f;
constexpr float PLAYER_HEIGHT = 1.5f;
constexpr float PLAYER_ARM = 0.1f;
constexpr float PLAYER_FASTER = 4.0f;
constexpr float PLAYER_DEFAULT = 2.0f;
constexpr float PLAYER_WIDTH = 1.0f;

// Bullets
constexpr size_t MAX_BULLETS = 256;
constexpr float BULLET_SPEED = 30.0f;
constexpr float BULLET_DAMAGE = 10.0f;
constexpr float FIRE_INTERVAL = 0.05f;
constexpr float RECHARGE_INTERVAL = 1.5f;
constexpr size_t MAGAZINE_SIZE = -1;

// global settings
constexpr long long WALL1 = -40;
constexpr long long WALL2 = 50;
constexpr float FLOOR_HEIGHT = 0.0f;
constexpr float GRAVITY = 9.18f;
constexpr size_t MAX_OBJECTS = 64;
constexpr float STAY_OUT_PADDING = 5.5f;
constexpr float POOR_CULLING = 0.25f;

// Glboa Light settings
constexpr size_t U_POINTS_SIZE = 10;

// Enemies
constexpr size_t MAX_ENEMIES = 64;
constexpr float  ENEMY_SPEED = 2.0f;
constexpr float ENEMY_LIFE_MAX = 100.0f;
// max values dont acts like constraints yet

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

struct entity3d {
  glm::vec3 pos;
  glm::vec3 size;
  glm::vec3 dir;
  float life;
  bool active;
  bool should_render;
  entity3d(glm::vec3 position_, glm::vec3 size_, glm::vec3 dir_, bool activated) : pos(position_), size(size_), dir(dir_), active(activated) {
    life = 100.0f;
    should_render = true;
  }
  entity3d() {}
};

struct obj3d {
  glm::vec3 pos;
  glm::vec3 size;
  bool should_render;
  obj3d(glm::vec3 position_, glm::vec3 size_) : pos(position_), size(size_) {
    should_render = true;
  }
  obj3d() {}
};

struct spot3d {
  glm::vec3 pos;
  bool should_render;
  spot3d(glm::vec3 position_) : pos(position_) {
    should_render = true;
  }
  spot3d() {}
};

template<class T>
concept O3D = requires (T t) {
  {t.pos};
  {t.size};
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

inline bool isEqualPadding(glm::vec3 a_pos, glm::vec3 a_size, glm::vec3 b_pos, glm::vec3 b_size) {
 return ((((a_pos.x + a_size.x) >= (b_pos.x - b_size.x)) &&
         ((a_pos.y + a_size.y) >= (b_pos.y - b_size.y)) &&
         ((a_pos.z + a_size.z) >= (b_pos.z - b_size.z))) &&
         (((a_pos.x - a_size.x) <= (b_pos.x + b_size.x)) &&
         ((a_pos.y - a_size.y) <= (b_pos.y + b_size.y)) &&
         ((a_pos.z - a_size.z) <= (b_pos.z + b_size.z))));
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
  GL::Texture             t_wall;
  GL::Texture             t_bullet;
  GL::Texture             t_enemie;
  GL::Texture             t_light;
  GL::Texture             t_sky;
  
  GL::PointLight          u_points[U_POINTS_SIZE];
  GL::SpotLight           u_flash;
  GL::DirectionalLight    u_sun;
  GL::LightingMap         u_map;

  GL::Constant<glm::vec3> u_view_pos;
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
  entity3d                entity_player;
  int                     last_jump;
  float                   jump_power;

  // Bullets
  float                   last_fired;
  size_t                  fired_bullets;
  float                   last_recharged;
  std::vector<Bullet>     Bullets;

  // World Objects
  std::vector<obj3d>      World;

  // Enemies
  std::vector<entity3d>   Enemies;

  // SoA
  StructOfArrays GameData;

  // Environment
  std::vector<spot3d>  p_floor;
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
