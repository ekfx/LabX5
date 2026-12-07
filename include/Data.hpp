#pragma once

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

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

