#pragma once

#include <cstdint>
#include <stdfloat>

#include "Camera.hpp"

struct Player {
  Camera camera;
  glm::vec3 pos, dir;
  glm::vec3 head, foot;

  std::int8_t life;
  std::int8_t armor;

  std::float16_t last_fire;
  std::float16_t last_recharge;
  std::int16_t fired_bullets;
};
