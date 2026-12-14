#pragma once

#include <glm/common.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/matrix.hpp>

namespace OBJECT {
  inline float              CUBE_RADIUS   = 0.5f;

struct ObjectProperties {
  glm::vec4 rot;
  glm::vec3 pos, size;
};

struct ObjectModel {
  glm::mat4 model;
  bool should_render;
};

inline void ObjectCalc(ObjectModel& om, const ObjectProperties& op, bool reset = true) {
  if (reset) om.model = glm::mat4(1.0f);
  om.model = glm::translate(om.model, op.pos);
  om.model = glm::rotate(om.model, glm::radians(op.rot.w), glm::vec3(op.rot));
  om.model = glm::scale(om.model, op.size);
}

struct Objects {
  std::vector<ObjectProperties> properties;
  std::vector<ObjectModel>      models;

  Objects() {}
  ~Objects() {}

  void Initialize(const std::vector<std::pair<std::string, std::string>>& setting_objects) {
    for (const auto& member : setting_objects) {
      std::string str = member.first;
      bool open_ = false;
      bool valuef = false;
   
      std::string value_str;
   
      float array[10];
   
      int j = 0;
      for (int i = 0; i < str.size(); i++) {
        if (str[i] == '(') {
          open_ = true;
        }
        else if (str[i] == ')') {
          open_ = false;
        } else {
          if (str[i] != ',' && str[i] != ')' && str[i] != '(') {
            valuef = true;
          }
          else  {
            valuef = false;
          }
   
          if (valuef) {
            value_str += str[i];
          } else {
            array[j] = std::stof(value_str);
            j++;
            value_str.clear();
            open_ = false;
            valuef = false;
          }
        }
      }
   
      ObjectModel objm;
      ObjectProperties objp;
      objp.pos = glm::vec3(array[0], array[1], array[2]);
      objp.size = glm::vec3(array[3], array[4], array[5]);
      objp.rot = glm::vec4(array[6], array[7], array[8], array[9]);
   
      ObjectCalc(objm, objp, true);
   
      models.push_back(objm);
      properties.push_back(objp);
    }
  }
};

}
