#pragma once

#include <cstdint>
#include <stdfloat>

struct Enemy {
  glm::vec3 pos, dir;

  std::float16_t life;
  std::float16_t armor;

  std::float16_t last_fired;
  std::float16_t last_recharged;
  std::int16_t fired_bullets;

  bool active; 
  bool should_render;
};
