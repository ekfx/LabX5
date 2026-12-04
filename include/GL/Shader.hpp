#pragma once

#include "Shader/ShaderData.hpp"
#include "Shader/ShaderObject.hpp"
#include "Shader/ShaderProgram.hpp"

namespace GL {
  // Change it as you want
  enum LOC : GLint {
    MODEL           = 0,
    VIEW            = 1,
    PROJECTION      = 2,

    TEXTURE_SLOT    = 3,
    VIEWER_POSITION = 4,
  };
}
