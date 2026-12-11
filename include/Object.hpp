#pragma once

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

struct ObjectProperties {
  glm::vec4 rot;
  glm::vec3 pos, size;
};

struct ObjectModel {
  glm::mat4 model;
  //bool active;
};

inline void ObjectCalc(const ObjectModel& om, const ObjectProperties& op, bool reset = true) {
  if (reset) om.model = glm::mat4(1.0f);
  om.model = glm::translate(om.model, op.pos);
  om.model = glm::rotate(om.model, glm::radians(op.rot.w), glm::vec3(op.rot));
  om.model = glm::scale(om.model, op.size);
}
