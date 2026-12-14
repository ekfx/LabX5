#pragma once

#include <glad/glad.h>
#include "Errors.hpp"
#include "Log.hpp"

#include <utility>

template <typename T>
concept IMAGE = requires(const T &obj) {
  { obj.width };
  { obj.height };
  { obj.channels };
  { obj.data };
};

namespace GL
{
class Texture
{
private:
  GLuint id = 0;
  int slot;
  int target;
  ERR log;

  void Generate(const int &texture_target, const int &texture_slot, int &width, int &height, const int &depth, void *data);

public:
  int Slot();
  GLuint MoveID();

  void Activate();
  void Bind();
  void Unbind();
  void Destroy();
  void ChangeID(const std::pair<GLuint, int>& tex);

  template <IMAGE T>
  Texture(const int &texture_target, const int &texture_slot, const int &depth, T &img)
  {
    Generate(texture_target, texture_slot, img.width, img.height, depth, img.data);
  }
  Texture(const int &texture_target, const int &texture_slot, int &width, int &height, const int &depth, void *data);
  Texture();
  ~Texture();

  template <IMAGE T>
  void Generate(const int &texture_target, const int &texture_slot, const int &depth, T &img)
  {
    Generate(texture_target, texture_slot, img.width, img.height, depth, img.data);
  }

  ERR Log();
  
};


} // namespace GL
