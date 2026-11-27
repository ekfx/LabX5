#define STB_IMAGE_IMPLEMENTATION
#include "Image.hpp"

GL::Image::Image(const std::string &location)
{
  std::filesystem::path path = location;
  path.make_preferred();
  data = stbi_load(path.string().c_str(), &width, &height, &channels, 4);

  if (!data)
  {
    log = ERR::FAILED_TO_LOAD_IMAGE;
  }
  else
  {
    log = ERR::SUCCESS;
  }
}

GL::Image::~Image()
{
  if (data)
  {
    stbi_image_free(data);
  }
};
