#pragma once

#include "Application.hpp"

#include "Display.hpp"
#include "Texture.hpp"
#include "Image.hpp"
#include "Primitives.hpp"
#include "GL/Buffer.hpp"
#include "GL/Shader.hpp"
#include "Camera.hpp"
#include "Processing.hpp"
#include "Data.hpp"
#include "Constants.hpp"
#include "Initializer.hpp"
#include "Bullet.hpp"
#include "Enemy.hpp"
#include "Object.hpp"
#include "Player.hpp"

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

inline std::string InitializerIndex = "settings/global.ini";
inline std::vector<std::string> InitializerPaths = {};

struct LabX5 : public Application {
  //////////////////////////////////////
  /// START GRAPHICS DATA
  GL::Shader              s_global;

  GL::VertexArrayObject   a_cube;
  GL::VertexBufferObject  b_cube;
  GL::VertexArrayObject   a_flat;
  GL::VertexBufferObject  b_flat;
  GL::Buffer              e_flat;
  GL::VertexArrayObject   a_sphere;
  GL::VertexBufferObject  b_sphere;
  GL::Buffer              e_sphere;
  std::vector<uint32_t>   i_sphere;

  GL::Constant<glm::mat4> u_model;
  GL::Constant<glm::mat4> u_view;
  GL::Constant<glm::mat4> u_projection;
  GL::Constant<int>       u_texture_slot;
  GL::Texture             t_floor;
  GL::Texture             t_wall;
  GL::Texture             t_bullet;
  GL::Texture             t_enemie;
  GL::Texture             t_light;
  
  GL::PointLight          u_points[LIGHT::U_POINTS_SIZE];
  GL::SpotLight           u_flash;
  GL::DirectionalLight    u_sun;
  GL::LightingMap         u_map;

  GL::Constant<glm::vec3> u_view_pos;

  Display hud;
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
  float                   life;
  float                   zoom;
  glm::vec3               player_dir;

  // Bullets
  float                   last_fired;
  size_t                  fired_bullets;
  float                   last_recharged;
  glm::vec3               cannon_pos;
  std::vector<Bullet>     Bullets;

  // World Objects
  std::vector<obj3d>      World;

  // Enemies
  std::vector<entity3d>   Enemies;
  float                   last_enemy_fire = 0.0f;
  size_t                  count;

  // Environment
  std::vector<spot3d>  p_floor;

  Player player;
  std::vector<Bullet> bullets;
  std::vector<Enemy> enemies;
  struct {std::vector<ObjectModel> m; std::vector<ObjectProperties> p;} world;
  struct {std::vector<ObjectModel> m; std::vector<ObjectProperties> p;} floor;
  /// END GAME DATA
  //////////////////////////////////////


  // ---
  

  //////////////////////////////////////
  /// START METHODS
  std::pair<GLuint, int> LoadTexture2D(const std::string& path);
  void InitInterface();
  void InitShaders();
  void InitBuffers();
  void InitTextures();
  void InitCardData();
  void InitData();

  void ProcessingEnemies(float frametime);
  void ProcessingBullets(float frametime);
  void ProcessingPlayer(float frametime);

  void Initialize() override;
  void Input(Keyboard& keyboard, Mouse& mouse, float frametime) override;
  void Processing(float frametime) override;
  void Rendering() override;
  void Release() override;
  /// END METHODS
  //////////////////////////////////////
};
