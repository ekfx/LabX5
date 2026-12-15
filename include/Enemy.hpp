#pragma once

#include <cstdint>
#include <stdfloat>
#include <string>
#include <unordered_map>
#include <random>

#include <glm/vec3.hpp>

// Enemies
namespace ENEMY {
inline const short unsigned int MAXIMUM = 128;
inline short unsigned int COUNT = 0;
inline float DISTANCE_ATTACK = 20.0f;
inline float DISTANCE_OUT = DISTANCE_ATTACK * 0.1f;
inline float FOV = 60.0f;
inline float SPEED = 1.5f;
inline float SPEED_FASTER = SPEED * 1.5f;
inline float SPEED_SLOWER = SPEED * 0.8f;
inline float HEIGHT = 1.5f;
inline float LIFE = 100.0f;

inline bool RANDOM_SPOTS = true;
inline float FRONT = 10.0f;
inline float BACK = -10.0f;
inline float SPOT_X = 0.0f;
inline float SPOT_Z = 0.0f;


struct Enemy {
  glm::vec3 pos, dir;

  float speed;
  float life;
  float armor;

  float last_fired;

  bool active; 
  bool should_render;
};

struct Enemies {
  std::vector<Enemy> instances; 

  Enemies() {}
  ~Enemies() {}

  void Initialize(const std::unordered_map<std::string, std::string>& setting_enemies) {
    ENEMY::COUNT            = (std::stof(setting_enemies.at(std::string("COUNT"))) > ENEMY::MAXIMUM) ? ENEMY::MAXIMUM : std::stof(setting_enemies.at("COUNT"));
    ENEMY::DISTANCE_ATTACK  =  std::stof(setting_enemies.at(std::string("DISTANCE_ATTACK")));
    ENEMY::FOV              =  std::stof(setting_enemies.at(std::string("FOV")));
    ENEMY::SPEED            =  std::stof(setting_enemies.at(std::string("SPEED")));
    ENEMY::FRONT            =  std::stof(setting_enemies.at(std::string("FRONT")));
    ENEMY::BACK             =  std::stof(setting_enemies.at(std::string("BACK")));
    ENEMY::HEIGHT           =  std::stof(setting_enemies.at(std::string("HEIGHT")));
    ENEMY::LIFE             =  std::stof(setting_enemies.at(std::string("LIFE")));
    ENEMY::SPOT_X           =  std::stof(setting_enemies.at(std::string("SPOT_X")));
    ENEMY::SPOT_Z           =  std::stof(setting_enemies.at(std::string("SPOT_Z")));
    ENEMY::RANDOM_SPOTS     = (setting_enemies.at(std::string("RANDOM_SPOTS")) == "true") ? true : false;

    std::random_device rd{};
    std::mt19937 mt{rd()};
    std::uniform_real_distribution<float> r(ENEMY::FRONT, ENEMY::BACK);

    if (ENEMY::RANDOM_SPOTS) {
      instances.reserve(ENEMY::COUNT);
      for (size_t i = 0; i < ENEMY::COUNT; i++) {
        instances.push_back({});
        instances[i].pos = glm::vec3(r(mt), ENEMY::HEIGHT, r(mt));
        instances[i].dir = glm::vec3(r(mt), 0.0f, r(mt));
        instances[i].active = true;
        instances[i].should_render = true;
        instances[i].life = ENEMY::LIFE;
        instances[i].speed = ENEMY::SPEED;
      }
    } else if (ENEMY::RANDOM_SPOTS){
      for (size_t i = 0; i < ENEMY::COUNT; i++) {
        instances.push_back({});
        instances[i].pos = glm::vec3(ENEMY::SPOT_X, ENEMY::HEIGHT, ENEMY::SPOT_Z);
        instances[i].dir = glm::vec3(r(mt), 0.0f, r(mt));
        instances[i].active = true;
        instances[i].should_render = true;
        instances[i].life = ENEMY::LIFE;
        instances[i].speed = ENEMY::SPEED;
      }
    } else {
      for (size_t i = 0; i < ENEMY::COUNT; i++) {
        instances.push_back({});
        instances[i].pos = glm::vec3(0.0f);
        instances[i].dir = glm::vec3(0.0f);
        instances[i].active = true;
        instances[i].should_render = true;
        instances[i].life = ENEMY::LIFE;
        instances[i].speed = ENEMY::SPEED;
      }
    }
  }
};

inline void UpdatePosition(Enemy& e, float frametime) {
  e.pos += e.dir * e.speed * frametime;
}

// returns true if is seeing the target
inline bool UpdateTarget(Enemy& e, const glm::vec3& target_pos) {
  if (glm::dot(target_pos - e.pos, e.dir) >= cos(ENEMY::FOV)) {
    e.dir = glm::normalize((target_pos - e.pos) * glm::vec3(1.0f, 0.0f, 1.0f));

    if (glm::distance(e.pos, target_pos) <= ENEMY::DISTANCE_ATTACK)
      return true;
    else 
      return false;

  } else {
    return false;
  }
}

inline void UpdateDirection(Enemy& e, const glm::vec3& dir) {
  e.dir = dir;
}

inline void UpdateCollisionBehavior(Enemy& e, float frametime) {
  e.pos -= e.dir * frametime;
  e.dir = e.dir * -0.8f;
}

inline void UpdateLife(Enemy& e) {
  if (e.life <= 0.0f) {
    e.active = false;
    e.should_render = false;
  }  
}

inline void UpdateRenderState(Enemy& e, bool should_render) {
  e.should_render = should_render;
}

} // namespace ENEMY
