#pragma once

#include <glad/glad.h>
#include <string>
#include <filesystem>

#include "Errors.hpp"
#include "Utility.hpp"

namespace GL {

class ShaderObject {
private:
  GLuint      id;
  GLuint      type;
  ERR         log;
  std::string infoLog;

public:
  ShaderObject(GLuint target, const std::filesystem::path& path) : type(target)
  {
    std::string tmp = Link(Load(path, log), path.string());

    const char* source = tmp.c_str();

    if (log != ERR::SUCCESS) {
      id = 0;
    } else {
      id = glCreateShader(type);
      glShaderSource(id, 1, &source, NULL);
      glCompileShader(id);

      int success;
      glGetShaderiv(id, GL_COMPILE_STATUS, &success);
      if (!success) {
        char ibuffer[2048];
        glGetShaderInfoLog(id, 2048, NULL, ibuffer);
        infoLog = std::string(ibuffer);
        log = ERR::SHADER_COMPILE_ERROR;
      } else {
        log = ERR::SUCCESS;
      }

    } 
  }

  ~ShaderObject() 
  {
    if (id != 0) 
      glDeleteShader(id);
  };

  void Delete() {
    if (id != 0) 
      glDeleteShader(id);
    
    infoLog.clear();
  }

  const std::string& Info() noexcept { return infoLog; }
  const ERR& Log()        noexcept { return log; }
  operator const GLuint&()  noexcept { return id; }

  ShaderObject& operator=(const ShaderObject&) = delete;
  ShaderObject(const ShaderObject&) = delete;
};

}
