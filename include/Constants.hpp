#pragma once

#include <stdfloat>
#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

// player
namespace PLAYER {
  inline float JUMP_MARGIN = 0.1f;
  inline float JUMP_INTERVAL = 0.25f;
  inline float JUMP_INCREMENT = 0.15f;

  inline float HEIGHT = 1.5f;
  inline float WIDTH = 1.0f;
  inline float HEIGHT_ARM = 0.1f;

  inline float SPEED_FASTER = 4.0f;
  inline float SPEED_DEFAULT = 2.0f;

  inline float MAX_LIFE = 100.0f;
  inline float ARMOR_DAMAGE_MULTIPLIER = 0.55f;

  inline float CANNON_SIZE_X = 0.25f;
  inline float CANNON_SIZE_Y = 0.25f;
  inline float CANNON_SIZE_Z = 0.75f;
  inline float RECHARGE_INTERVAL = 1.5f;
  inline short unsigned int MAGAZINE_SIZE = 240;
}

// Bullets
namespace BULLET {
  inline short unsigned int MAXIMUM = 256;
  inline float SPEED = 30.0f;
  inline float DAMAGE = 10.0f;
  inline float FIRE_INTERVAL = 0.15f;
  inline float ANTIGRAVITY = 0.05f;
  inline glm::vec3 SIZE = glm::vec3(0.125f);
}

namespace GLOBAL {
  inline int FRONT = -20;
  inline int BACK = 20;
  inline float TOP = 100.0f;
  inline float BOTTOM = 0.0f;

  inline float POOR_CULLING = 0.25f;
  inline float BACK_DRAW_DISTANCE = 5.0f;

  inline glm::vec3 ENTITY_SIZE = glm::vec3(0.5f, PLAYER::HEIGHT, 0.5f); 
}

namespace WORLD {
  inline short unsigned int MAXIMUM = 32;
  inline float CUBE_RADIUS = 0.5f;
}

namespace CAMERA {
  inline float FOV = 90.0f;
  inline float FOV_ZOOM = 30.0f;
}

namespace PHYSICS {
  inline float SPEED_MULTIPLIER = 0.9999f;
  inline float COLLISION_MULTIPLIER = 0.5f;
  inline float GRAVITY = 9.18f;
}

// Glboa Light settings
namespace LIGHT {
  constexpr short unsigned int U_POINTS_SIZE = 10;
}

// Enemies
namespace ENEMY {
  inline short unsigned int MAXIMUM = 64;
  inline float DISTANCE_ATTACK = 20.0f;
  inline float FOV = 60.0f;
  inline float SPEED = 1.5f;
}

// max values dont acts like constraints yet

