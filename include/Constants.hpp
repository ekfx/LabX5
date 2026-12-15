#pragma once

#include <string>
#include <stdfloat>
#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

namespace GLOBAL {
  inline std::string GLOBAL_PATH = "settings/global.ini";
  inline glm::vec3   LEVEL_CHANGER;
  inline int         BULLET_PATH = 0;
  inline int         ENEMY_PATH = 1;
  inline int         OBJECT_PATH = 2;
  inline int         PLAYER_PATH = 3;
  inline int         NEXT_GAME = 4;
  inline int         LEVEL_SPOT = 5;

  inline int         FRONT = -15;
  inline int         BACK = 15;
  inline float       TOP = 100.0f;
  inline float       BOTTOM = 0.0f;
  inline float       DEF_BOTTOM = 0.0f;

  inline float       POOR_CULLING = 0.25f;
  inline float       BACK_DRAW_DISTANCE = 5.0f;

  inline glm::vec3   ENTITY_SIZE = glm::vec3(0.5f, 1.5f, 0.5f); 
}

namespace PHYSICS {
  inline float       SPEED_MULTIPLIER = 0.9999f;
  inline float       COLLISION_MULTIPLIER = 50000.0f;
  inline float       GRAVITY = 9.18f;
}

// Glboa Light settings
namespace LIGHT {
  constexpr short unsigned int U_POINTS_SIZE = 10;
}



// max values dont acts like constraints yet

