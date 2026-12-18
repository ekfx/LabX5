#pragma once

#include <glad/glad.h>

namespace GL
{
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// PROTOTYPE
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class Buffer
{
protected:
  GLint target = 0;
  GLuint id = 0;

public:
  Buffer(const GLint& target_) : target(target_) {
    glGenBuffers(1, &id);
  }

  Buffer() {
    glGenBuffers(1, &id);
  };

  ~Buffer() { 
    // only deletes if isnt equal to zero
    if (id != 0) glDeleteBuffers(1, &id); 
  }

  void SetTarget(const GLint& target_) {
    if (target == 0) target = target_;
  }

  void Destroy() { 
    if (id != 0) glDeleteBuffers(1, &id); 
  }

  void Bind() { 
    glBindBuffer(target, id); 
  }

  void Unbind() { 
    glBindBuffer(target, 0); 
  }
  
  void Data(const int &size, void *data, const int &draw) {
    glBufferData(target, size, data, draw);
  }

  void BindBase(int binding) {
    glBindBufferBase(target, binding, id);
  }

  GLint GetTarget() {return target;}
  operator GLuint &() { return id; }
  Buffer& operator=(const Buffer&) = delete;
  Buffer(const Buffer&) = delete;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// GL_ARRAY_BUFFER
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class VertexBufferObject : public Buffer
{
protected:
  int n_attrib = 0;
  int index = 0;

public:
  VertexBufferObject() {
    Buffer::target = GL_ARRAY_BUFFER;
    glGenBuffers(1, &id);
  }

  void Data(const int &size_in_bytes, void *data, const int &draw, const int &total_n_of_attributes) {
    n_attrib = total_n_of_attributes;
    glBufferData(target, size_in_bytes, data, draw);
  }

  void Pointer(const int &index, const int &quantity, const int &type, const int &normalized, const int &stride, int &begin)
  {
    glVertexAttribPointer(index, quantity, type, normalized, stride, static_cast<void *>(&begin));
    glEnableVertexAttribArray(index);
  }

  // Default for floats and not normalized data:
  void Pointer(const int &quantity, const int &begin)
  {
    glVertexAttribPointer(index, quantity, GL_FLOAT, GL_FALSE, n_attrib * sizeof(float), (void *)(begin * sizeof(float)));
    glEnableVertexAttribArray(index);
    index++;
  }
};

} // namespace GL
