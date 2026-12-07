#pragma once

#include "Constants.hpp"

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

inline void CutOffVision(const glm::vec3& viewer_position, const glm::vec3& viewer_dir, const glm::vec3& tartget_position, bool& renderizable) {
  if (glm::dot(glm::normalize(viewer_dir), glm::normalize(tartget_position - viewer_position)) <= POOR_CULLING && glm::distance(tartget_position, viewer_position) >= 5.0f) {
    renderizable = false;
  } else {
    renderizable = true;
  }
}

inline void CollisionPush(glm::vec3& position, const glm::vec3& direction, float frametime) {
  if (direction.x <= 0.0f && direction.y <= 0.0f && direction.z <= 0.0f) {
    position += glm::vec3(STAY_OUT_PADDING) * frametime;
  } else if (position.x > 0.0f){
    position += glm::vec3(-STAY_OUT_PADDING, STAY_OUT_PADDING, STAY_OUT_PADDING) * frametime;
  } else if (position.y > 0.0f){
    position += glm::vec3(STAY_OUT_PADDING, -STAY_OUT_PADDING, STAY_OUT_PADDING) * frametime;
  } else if (position.z > 0.0f){
    position += glm::vec3(STAY_OUT_PADDING, STAY_OUT_PADDING, -STAY_OUT_PADDING) * frametime;
  }
}

inline bool CollideBounds(const glm::vec3& position) {
  return (position.x >= WALL1 * -1.0f || position.x <= WALL1 ||
          position.z <= WALL2 * -1.0f || position.z >= WALL2 ||  
          position.y >= MAX_HEIGHT    || position.y <= CUBE_RADIUS);
}

inline void Gravity(glm::vec3& position, float frametime, float multiplier = 1.0f) {
  position -= GRAVITY * frametime * multiplier;
}

template<class T>
concept O3D = requires (T t) {
  {t.pos};
  {t.size};
};

template<O3D T1, O3D T2>
inline bool Collides(T1 a, T2 b) {
 return ((((a.pos.x + a.size.x) >= (b.pos.x - b.size.x)) &&
         ((a.pos.y + a.size.y) >= (b.pos.y - b.size.y)) &&
         ((a.pos.z + a.size.z) >= (b.pos.z - b.size.z))) &&
         (((a.pos.x - a.size.x) <= (b.pos.x + b.size.x)) &&
         ((a.pos.y - a.size.y) <= (b.pos.y + b.size.y)) &&
         ((a.pos.z - a.size.z) <= (b.pos.z + b.size.z))));
}
