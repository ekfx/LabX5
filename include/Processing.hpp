#pragma once

#include "Constants.hpp"
#include "Object.hpp"

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

#include <unordered_map>

template<typename T>
inline size_t FindInactive(const std::vector<T>& array) {
  size_t i = 0;
  for (auto& member : array) {
    if (!member.active) return i;
    i++;
  }
  return -1;
}

// checks if entity1 is inside entity0 vision
inline bool IsInsideVision(const glm::vec3& entity0_pos, const glm::vec3& entity0_dir, const glm::vec3& entity1_pos, float fov) {
  /*
      dir
    \  ^  /
     \ | /
      \|/
       0 <----- 1
         dir
       
  */
  return (glm::dot(entity0_pos - entity1_pos, entity0_dir) <= cos(fov)); // dot returns as cossine value
}

inline void CutOffVision(const glm::vec3& viewer_position, const glm::vec3& viewer_dir, const glm::vec3& tartget_position, bool& renderizable) {
  if (glm::dot(glm::normalize(viewer_dir), glm::normalize(tartget_position - viewer_position)) <= GLOBAL::POOR_CULLING && glm::distance(tartget_position, viewer_position) >= 5.0f) {
    renderizable = false;
  } else {
    renderizable = true;
  }
}

inline bool CollideBounds(const glm::vec3& position) {
  return (position.x >= GLOBAL::FRONT * -1.0f || position.x <= GLOBAL::FRONT ||
          position.z <= GLOBAL::BACK * -1.0f || position.z >= GLOBAL::BACK ||  
          position.y >= GLOBAL::TOP    || position.y <= OBJECT::CUBE_RADIUS);
}

struct _3D { 
  glm::vec3 pos; 
  glm::vec3 size; 
};

template<class T>
concept O3D = requires (T t) 
{ {t.pos}; {t.size}; };

template<O3D T1, O3D T2>
inline bool Collides(T1 a, T2 b) {
 return ((((a.pos.x + a.size.x) >= (b.pos.x - b.size.x)) &&
         ((a.pos.y + a.size.y) >= (b.pos.y - b.size.y)) &&
         ((a.pos.z + a.size.z) >= (b.pos.z - b.size.z))) &&
         (((a.pos.x - a.size.x) <= (b.pos.x + b.size.x)) &&
         ((a.pos.y - a.size.y) <= (b.pos.y + b.size.y)) &&
         ((a.pos.z - a.size.z) <= (b.pos.z + b.size.z))));
}

inline bool Collides(_3D a, _3D b) {
 return ((((a.pos.x + a.size.x) >= (b.pos.x - b.size.x)) &&
         ((a.pos.y + a.size.y) >= (b.pos.y - b.size.y)) &&
         ((a.pos.z + a.size.z) >= (b.pos.z - b.size.z))) &&
         (((a.pos.x - a.size.x) <= (b.pos.x + b.size.x)) &&
         ((a.pos.y - a.size.y) <= (b.pos.y + b.size.y)) &&
         ((a.pos.z - a.size.z) <= (b.pos.z + b.size.z))));
}

inline glm::vec3 to_vec3(const std::string& str) {
  std::string value = str;
  std::string buf;
  glm::vec3 v;

  int i = 0;
  for (int j = 0; j < value.size(); j++) {
    if (value[j] == '(') {
      continue;
    } else if (value[j] == ',' || value[j] == ')') {
      v[i] = std::stof(buf);
      buf.clear();
      i++;
      continue;
    } else {
      buf += value[j];
    }
  }


  return v;
}

inline bool IsSeeing(const glm::vec3& pos, const glm::vec3& dir, const glm::vec3& target_pos, float fov) {
  return (glm::dot(target_pos - pos, dir) >= cos(fov));
}
