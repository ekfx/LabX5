#pragma once

#include <vector>
#include <glm/glm.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/matrix_transform.hpp>

class fiery_data {
public:
  struct entity_data {
    glm::vec3 position;
  };

  struct visual_data {
    glm::mat4 model;
    float     offset;
  };

  struct group_data {
    entity_data  entity;
    visual_data  visual;
  };


private:
  std::vector<entity_data> entities;
  std::vector<visual_data> visuals;

public:
  fiery_data(size_t count) {
    entities.resize(count);
    visuals.resize(count);
  }

  fiery_data() {}

  void resize(size_t count) {
    entities.resize(count);
    visuals.resize(count);
  }
  
  void clear() {
    entities.clear();
    visuals.clear();
  }

  void push_back(const entity_data& entity, const visual_data& visual) {
    entities.push_back(entity);
    visuals.push_back(visual);
  }

  void push_back(const group_data& group) {
    entities.push_back(group.entity);
    visuals.push_back(group.visual);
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

  std::vector<entity_data>& get_entity_array() { return entities; }
  std::vector<visual_data>& get_visual_array() { return visuals; }
};
