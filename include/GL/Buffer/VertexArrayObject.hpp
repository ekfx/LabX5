#pragma once

#include <glad/glad.h>

namespace GL
{
class VertexArrayObject
{
private:
  GLuint id;

public:
  VertexArrayObject() { glGenVertexArrays(1, &id); }
  ~VertexArrayObject() { Destroy(); }
  void Destroy() { if (id != 0) glDeleteVertexArrays(1, &id); }

  void Bind() { glBindVertexArray(id); }
  void Unbind() { glBindVertexArray(0); }

  operator GLuint() const noexcept { return id; }
  VertexArrayObject& operator=(const VertexArrayObject&) = delete;
  VertexArrayObject(const VertexArrayObject&) = delete;
};

} // namespace GL
