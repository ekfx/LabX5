#pragma once

#include <cstdint>
#include <stdfloat>

#include "Constants.hpp"
#include "Camera.hpp"
#include "Processing.hpp"

namespace PLAYER {
inline float              JUMP_MARGIN = 0.1f;
inline float              JUMP_INTERVAL = 0.25f;
inline float              JUMP_INCREMENT = 0.15f;

inline glm::vec3          SIZE;
inline float              HEIGHT_ARM = 0.1f;

inline float              SPEED_FASTER = 4.0f;
inline float              SPEED_DEFAULT = 2.0f;

inline float              MAX_LIFE = 100.0f;
inline float              ARMOR_DAMAGE_MULTIPLIER = 0.55f;

inline glm::vec3          CANNON_SIZE = glm::vec3(0.25f, 0.25f, 0.75f);
inline float              RECHARGE_INTERVAL = 1.5f;
inline short unsigned int MAGAZINE_SIZE = 240;
inline glm::vec3          POS;

struct Player {
  Camera camera;
  glm::vec3 pos, dir, size;
  glm::vec3 head, foot;

  float speed;
  int life;
  int armor;

  float jump_power;
  float last_jump;
  float last_fire;
  float last_recharge;
  int fired_bullets;

  Player() {}
  ~Player() {}

  void Initialize(const std::unordered_map<std::string, std::string>& setting_player) {
    JUMP_MARGIN             = std::stof(setting_player.at(std::string("JUMP_MARGIN")));
    JUMP_INTERVAL           = std::stof(setting_player.at(std::string("JUMP_INTERVAL")));
    JUMP_INCREMENT          = std::stof(setting_player.at(std::string("JUMP_INCREMENT")));
    SIZE                    = to_vec3(setting_player.at(std::string("SIZE")));
    HEIGHT_ARM              = std::stof(setting_player.at(std::string("HEIGHT_ARM")));
    SPEED_FASTER            = std::stof(setting_player.at(std::string("SPEED_FASTER")));
    SPEED_DEFAULT           = std::stof(setting_player.at(std::string("SPEED_DEFAULT")));
    MAX_LIFE                = std::stof(setting_player.at(std::string("MAX_LIFE")));
    ARMOR_DAMAGE_MULTIPLIER = std::stof(setting_player.at(std::string("ARMOR_DAMAGE_MULTIPLIER")));
    CANNON_SIZE             = to_vec3(setting_player.at(std::string("CANNON_SIZE")));
    RECHARGE_INTERVAL       = std::stof(setting_player.at(std::string("RECHARGE_INTERVAL")));
    MAGAZINE_SIZE           = std::stof(setting_player.at(std::string("MAGAZINE_SIZE")));
    POS                     = to_vec3(setting_player.at(std::string("POS")));

    size = SIZE;
    POS = POS + glm::vec3(0.0f, SIZE.y, 0.0f);                               
    pos = POS;                               
    camera.Set(SPEED, speed);                                           
    camera.GetPosition() -= glm::vec3(0.0f, 20.0f, 0.0f);                      
    camera.GetFront() = glm::vec3(0.0f, -1.0f, 0.0f);                          
    head = glm::vec3(0.0f, SIZE.y, 0.0f);                              
    foot = pos - glm::vec3(0.0f, head.y - SIZE.y, 0.0f); 
    life = MAX_LIFE;                                                   
  }

  void Process(float frametime) {
    if (fired_bullets >= MAGAZINE_SIZE) {
      fired_bullets = 0;
      last_recharge = (unsigned int)-1;
    }
   
    // cheks if is colliding in the map border
    if (CollideBounds(pos)) {
      pos -= dir * PHYSICS::COLLISION_MULTIPLIER *frametime;
    }
   
    pos += dir;
    dir = glm::vec3(0.0f);  
   
    // calculates head's and foot's player
    head = camera.GetPosition();
    foot = camera.GetPosition();
    foot.y -= SIZE.y;
  
    /*
    // adds jump to position and gravity to jump power
    if (jump_power > 0.0f) {
      jump_power -= PHYSICS::GRAVITY * frametime;
    } else {
      jump_power = 0.0f;
    }
   
    if (pos.y > GLOBAL::BOTTOM) {
      pos.y += jump_power * frametime;
    }
    */
   
    if (life <= 0.0f) {
      pos = POS;
      life = MAX_LIFE;
    }
   
    // adds gravity to player
    if (foot.y >= GLOBAL::BOTTOM) {
      pos.y -= PHYSICS::GRAVITY * frametime;
    } else {
      foot.y = 0.0f;
    }
   
    camera.GetPosition() = pos * glm::vec3(1.0f);
  }
};



}
