#pragma once

#include <cstdint>

enum class ERR : std::uint16_t
{
  // Global
  SUCCESS                         = 0x0000,
  FAIL                            = 0xffff,

  // File Stream
  FAILED_OPEN_FILE                = 0x0010,
  FILE_DONT_EXISTS                = 0x0011,
  NULL_CALLBACK                   = 0x0012,

  // String
  EMPTY_STRING                    = 0x0020,

  // Shader
  SHADER_LINK_ERROR               = 0x0030,
  FAILED_INSERT_VALUE             = 0x0031,
  UNIFORM_NOT_FOUND_TO_GET        = 0x0032,
  UNIFORM_NOT_FOUND_TO_SET        = 0x0033,
  SHADER_COMPILE_ERROR            = 0x0034,
  NOT_SUPPORTED_UNIFORM_TYPE      = 0x0035,
  STRUCT_NOT_FOUND_TO_GET         = 0x0036,
  STRUCT_NOT_FOUND_TO_SET         = 0x0037,

  // Window
  FAILED_INITIALIZE_WINDOW        = 0x0040,
  FAILED_CREATE_WINDOW            = 0x0041,
  FAILED_LOAD_GL_LOADER           = 0x0042,

  // Texture
  FAILED_TO_LOAD_IMAGE            = 0x0050,
  NOT_SUPPORTED_TEXTURE_TARGET    = 0x0051,
};
