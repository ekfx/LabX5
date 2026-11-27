#include "GL/Shader/ShaderProgram.hpp"


GL::Shader::Shader() 
{
  id = glCreateProgram();
}

GL::Shader::~Shader() 
{
  Destroy();
}

void GL::Shader::Use() { 
    glUseProgram(id);
}

void GL::Shader::Destroy() {
  if (id != 0) 
    glDeleteProgram(id);
}

void GL::Shader::Attach(GLuint ids) {
  glAttachShader(id, ids);
}

ERR GL::Shader::Link() {
  glLinkProgram(id);

  int success;
  glGetProgramiv(id, GL_LINK_STATUS, &success);
  if (!success) {
    char ibuffer[2048];
    glGetProgramInfoLog(id, 2048, NULL, ibuffer);
    infoLog = std::string(ibuffer);
    return ERR::SHADER_LINK_ERROR;
  } else {
    return ERR::SUCCESS;
  }
}

void GL::Shader::Detach(GLuint ids) {
  glDetachShader(id, ids);
}

