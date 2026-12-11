#pragma once

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

struct Bullet {
  glm::vec3 pos, dir; 
  bool active;
  bool should_render;

  Bullet() { active = false; should_render = false; }
  void Set(const glm::vec3& pos_, const glm::vec3& dir_) {
    pos = pos_;
    dir = dir_;
    active = true;
    should_render = true;
  }
};
