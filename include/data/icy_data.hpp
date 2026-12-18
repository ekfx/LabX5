#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/matrix_transform.hpp>

// use this one for more complex data such as heavy lights
class icy_data {
public:
  struct generic_data {
    float attributef[8];
    int   attributei[8];
  };

  struct entity_data {
    glm::vec3 size;
    glm::vec3 position;
    glm::vec3 direction;
    glm::vec4 rotation; // the 4th attrib is the degrees of rotation.
  };

  struct visual_data {
    glm::mat4 model;
    glm::vec4 sliders;
    float     offset;
  };

  struct group_data {
    generic_data data;
    entity_data  entity;
    visual_data  visual;
  };

private:
  std::vector<generic_data>   datas;
  std::vector<entity_data> entities;
  std::vector<visual_data> visuals;

public:

  icy_data(size_t count) {
    datas.resize(count);
    entities.resize(count);
    visuals.resize(count);
  }

  icy_data() {}

  void resize(size_t count) {
    datas.resize(count);
    entities.resize(count);
    visuals.resize(count);
  }
  
  void clear() {
    datas.clear();
    entities.clear();
    visuals.clear();
  }

  void push_back(const generic_data& data, const entity_data& entity, const visual_data& visual) {
    datas.push_back(data);
    entities.push_back(entity);
    visuals.push_back(visual);
  }

  void push_back(const group_data& group) {
    datas.push_back(group.data);
    entities.push_back(group.entity);
    visuals.push_back(group.visual);
  }

  generic_data* get_generic_data() {
    return datas.data();
  }

  entity_data* get_entity_data() {
    return entities.data();
  }

  visual_data* get_visual_data() {
    return visuals.data();
  }

  size_t size() {
    return visuals.size();
  }

  std::vector<generic_data>& get_generic_array() { return datas; }
  std::vector<entity_data>& get_entity_array() { return entities; }
  std::vector<visual_data>& get_visual_array() { return visuals; }
};
