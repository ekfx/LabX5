#pragma once

#include "Constants.hpp"

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

template<typename T>
inline size_t FindInactive(const std::vector<T>& array) {
  size_t i = 0;
  for (auto& member : array) {
    if (!member.active) return i;
    i++;
  }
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
          position.y >= GLOBAL::TOP    || position.y <= WORLD::CUBE_RADIUS);
}

struct _3D { glm::vec3 pos; glm::vec3 size; };

template<class T>
concept O3D = requires (T t) 
{ {t.pos}; {t.size}; } ||
{ {std::is_same_v<T, _3D>} };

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
