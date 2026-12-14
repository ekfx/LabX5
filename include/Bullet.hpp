#pragma once

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

#include <unordered_map>
#include <string>
#include <vector>

#include "Processing.hpp"

// Bullets
namespace BULLET {

inline const short unsigned int MAXIMUM = 256;
inline short unsigned int COUNT = 0;
inline float SPEED = 30.0f;
inline float DAMAGE = 5.0f;
inline float FIRE_INTERVAL = 0.15f;
inline glm::vec3 SIZE = glm::vec3(0.125f);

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

struct Bullets {
  std::vector<Bullet> instances;

  Bullets() {}
  ~Bullets() {}

  void Initialize(const std::unordered_map<std::string, std::string>& settings_bullets) {
    COUNT              = (std::stof(settings_bullets.at(std::string("COUNT"))) > BULLET::MAXIMUM) ? BULLET::MAXIMUM : std::stof(settings_bullets.at(std::string("COUNT")));
    SPEED              = std::stof(settings_bullets.at(std::string("SPEED")));
    DAMAGE             = std::stof(settings_bullets.at(std::string("DAMAGE")));
    FIRE_INTERVAL      = std::stof(settings_bullets.at(std::string("FIRE_INTERVAL")));
    SIZE               = to_vec3(settings_bullets.at(std::string("SIZE")));

    instances.resize(BULLET::COUNT);
  }

  void Shoot(const glm::vec3& pos, const glm::vec3& dir) {
    auto i = FindInactive(instances);
    auto& b = instances[i];
    b.pos = pos + dir;
    b.dir = dir;
    b.active = true;
  }
};

inline void UpdatePosition(Bullet& b, float frametime) {
  b.pos += b.dir * BULLET::SPEED * frametime;
}

inline void UpdateState(Bullet& b, bool active) {
  b.active = active;
}

inline void UpdateRenderState(Bullet& b, bool should_render) {
  b.should_render = should_render;
}

inline size_t FindInactive(const std::vector<Bullet>& array) {
  for (size_t i = 0; i < array.size(); i++) {
    if (!array[i].active) return i;
  }

  return -1;
}



} // namespace BULLET
