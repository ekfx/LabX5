#pragma once

#include <stbi/stb_image.h>
#include <filesystem>
#include <string>
#include "Errors.hpp"

namespace GL
{

struct Image
{
  int width;
  int height;
  int channels;
  unsigned char *data;
  ERR log;

  Image(const std::string &location);
  ~Image();
};

}; // namespace IMAGE
