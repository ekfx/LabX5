#include "Texture.hpp"

////////////////////////////////////////////////////////////////////////////////////////////////////
// Public

void GL::Texture::Generate(const int &texture_target, const int &texture_slot, int &width, int &height, const int &depth, void *data)
{
  target = texture_target;
  slot = texture_slot;
  glActiveTexture(slot);
  glGenTextures(1, &id);
  glBindTexture(target, id);
  glTexParameteri(target, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(target, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(target, GL_TEXTURE_WRAP_R, GL_REPEAT);
  glTexParameteri(target, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(target, GL_TEXTURE_MAG_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  if (target == GL_TEXTURE_2D)
  {
    glTexImage2D(target, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(target);
    log = ERR::SUCCESS;
  }
  else if (target == GL_TEXTURE_3D)
  {
    glTexImage3D(target, 0, GL_RGBA, width, height, depth, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(target);
    log = ERR::SUCCESS;
  }
  else
  {
    log = ERR::NOT_SUPPORTED_TEXTURE_TARGET;
  }
}

GL::Texture::Texture() {};

GL::Texture::~Texture()
{
  Destroy();
}

void GL::Texture::Destroy()
{
  if (id != 0) glDeleteTextures(1, &id);
}

////////////////////////////////////////////////////////////////////////////////////////////////////
// Private

int GL::Texture::Slot() {
  return (slot - GL_TEXTURE0);
}

GLuint GL::Texture::MoveID() {
  GLuint id_ = id;
  id = 0;
  return id_;
}

void GL::Texture::ChangeID(const std::pair<GLuint, int>& tex) {
  slot = tex.second;
  if (id == 0) {
    id = tex.first;
  }
}

void GL::Texture::Activate()
{
  glActiveTexture(slot);
}
void GL::Texture::Bind()
{
  glBindTexture(target, id);
}

void GL::Texture::Unbind()
{
  glBindTexture(target, 0);
}

GL::Texture::Texture(const int &texture_target, const int &texture_slot, int &width, int &height, const int &depth, void *data)
{
  Generate(texture_target, texture_slot, width, height, depth, data);
}

ERR GL::Texture::Log() { 
  return log; 
}


