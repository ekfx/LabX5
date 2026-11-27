#pragma once

#include <glad/glad.h>
#include <vector>
#include <string>
#include <utility>
#include <filesystem>
#include <glm/matrix.hpp>
#include <glm/vec4.hpp>
#include <glm/vec3.hpp>
#include <glm/vec2.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Utility.hpp"
#include "Errors.hpp"
#include "GL/Shader/ShaderData.hpp"

namespace GL {

//////////////////////////////////////////////////////////////////////
/// Program

void CreatePrograms(std::vector<GLint>& array) {
    for (auto& id : array) {
        id = glCreateProgram();
    }
}

void DestroyPrograms(const std::vector<GLint>& array) {
    for (auto id : array) {
        if (id != 0) glDeleteProgram(id);
    }
}

void AttachShaders(GLint program, const std::vector<GLuint>& id_shaders) {
    for (auto id : id_shaders) {
        glAttachShader(program, id);
    }
}

void DetachShaders(GLint program, const std::vector<GLuint>& id_shaders) {
    for (auto id : id_shaders) {
        glDetachShader(program, id);
    }
}

void LinkShaders(const std::vector<GLint>& array) {
    for (auto id : array) {
        glLinkProgram(id);
    }
}

std::vector<std::pair<int, std::string>> LinkShadersStatus(const std::vector<GLint>& array) {
  int success;
  std::vector<std::pair<int, std::string>> list;

  int i = 0;
  for (auto id : array) {
    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (!success) {
      char ibuffer[2048];

      glGetProgramInfoLog(id, 2048, NULL, ibuffer);
      auto infoLog = std::string(ibuffer);

      list.push_back({i, infoLog});
    }
    i++;
  }

  return list;
}

template<class T>
std::vector<std::pair<int,ERR>> GetUniform(GLint program, const std::vector<GL::Uniform<T>>& uniforms) {
  std::vector<std::pair<int,ERR>> list;

  int i = 0;
  for (auto& data : uniforms) {
    GLint loc = glGetUniformLocation(program, data.identifier.c_str());
    if (loc == -1) {
      list.push_back({i, ERR::UNIFORM_NOT_FOUND_TO_GET});
    } else {
      data.location = loc;
    } 
    i++;
  }

  return list;
}

template<class T>
std::vector<std::pair<int, ERR>> SetUniform(const std::vector<GL::Uniform<T>>& uniforms) {
  std::vector<std::pair<int, ERR>> list;

  int i = 0;
  for (auto& data : uniforms) {
    if (data.location == -1) {
      list.push_back({i, ERR::UNIFORM_NOT_FOUND_TO_SET});
    }
    
    if constexpr (std::is_integral_v<decltype(data.value)>)
    {
      glUniform1i(data.location, data.value);
    }
    else if constexpr (std::is_floating_point_v<decltype(data.value)>)
    {
      glUniform1f(data.location, data.value);
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::vec4>)
    {
      glUniform4fv(data.location, 1, glm::value_ptr(data.value));
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::vec3>)
    {
      glUniform3fv(data.location, 1, glm::value_ptr(data.value));
    }
    else if constexpr (std::is_same_v< decltype(data.value) ,glm::vec2>)
    {
      glUniform2fv(data.location, 1, glm::value_ptr(data.value));
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::mat4>)
    {
      glUniformMatrix4fv(data.location, 1, GL_FALSE, glm::value_ptr(data.value));
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::mat3>)
    {
      glUniformMatrix3fv(data.location, 1, GL_FALSE, glm::value_ptr(data.value));
    }
    else if constexpr (std::is_same_v<decltype(data.value), glm::mat2>)
    {
      glUniformMatrix2fv(data.location, 1, GL_FALSE, glm::value_ptr(data.value));
    } else {
      list.push_back({i, ERR::NOT_SUPPORTED_UNIFORM_TYPE});
    }

    i++;
  }
}

template<class T>
  requires requires (T& t) { {std::is_same_v<T, GL::Light>}; } ||
           requires (T& t) { {std::is_same_v<T, GL::LightingMap>}; } ||
           requires (T& t) { {std::is_same_v<T, GL::Material>}; }
std::vector<std::pair<int, ERR>> SetStruct(std::vector<T>& data_array) {
  std::vector<std::pair<int, ERR>> list;

  int i = 0;
  for (auto data : data_array) {
    if constexpr (std::is_same_v<T, GL::LightingMap>) {
      if (SetUniform(data.diffuse)    != ERR::SUCCESS ||
          SetUniform(data.specular)   != ERR::SUCCESS ||
          SetUniform(data.shininess)  != ERR::SUCCESS) 
      { 
        list.push_back({i, ERR::STRUCT_NOT_FOUND_TO_SET}); 
      }  
    } else if constexpr (std::is_same_v<T, GL::Light>) {
      if (SetUniform(data.vec) != ERR::SUCCESS  ||
          SetUniform(data.ambient)    != ERR::SUCCESS ||
          SetUniform(data.diffuse)    != ERR::SUCCESS ||
          SetUniform(data.specular)   != ERR::SUCCESS ||
          SetUniform(data.constant)  != ERR::SUCCESS ||
          SetUniform(data.linear)     != ERR::SUCCESS ||
          SetUniform(data.quadratic)  != ERR::SUCCESS) 
      { 
        list.push_back({i, ERR::STRUCT_NOT_FOUND_TO_SET}); 
      }
   
    } else if constexpr (std::is_same_v<T, GL::Material>) {
      if (SetUniform(data.ambient)    != ERR::SUCCESS ||
          SetUniform(data.diffuse)    != ERR::SUCCESS ||
          SetUniform(data.specular)   != ERR::SUCCESS ||
          SetUniform(data.shininess)  != ERR::SUCCESS ) 
      { 
        list.push_back({i, ERR::STRUCT_NOT_FOUND_TO_SET});
      }
    }

    i++;
  }

  return list;
}

template<class T>
  requires requires (T& t) { {std::is_same_v<T, GL::Light>}; } ||
           requires (T& t) { {std::is_same_v<T, GL::LightingMap>}; } ||
           requires (T& t) { {std::is_same_v<T, GL::Material>}; }
std::vector<std::pair<int, ERR>> GetStruct(std::vector<T>& data_array) {
  std::vector<std::pair<int, ERR>> list;

  int i = 0;
  for (auto data : data_array) {
     

    i++;
  }

  return list;
}

//////////////////////////////////////////////////////////////////////
/// Objects

void CreateShaders(GLuint target, std::vector<GLuint>& shader_array, const std::vector<std::filesystem::path>& path_array) {
  ERR log;
  std::filesystem::path path_;
  std::string source_code;
  GLint id;

  for (auto& path : path_array) {
    path_ = path;
    path_.make_preferred();
    source_code = Load(path_, log);
    const char* source = source_code.c_str();

    if (log != ERR::SUCCESS) {
      id = 0;
    } else {
      id = glCreateShader(target);
      glShaderSource(id, 1, &source, NULL);
      glCompileShader(id);
    }

    shader_array.push_back(id);
  }
}

void DestroyShaders(const std::vector<GLuint>& shader_array) {
  for (auto id : shader_array) {
    glDeleteShader(id);
  }
}

std::vector<std::pair<int, std::string>> CreateShadersStatus(const std::vector<GLuint>& array) {
  int success;
  std::vector<std::pair<int, std::string>> list;

  int i = 0;
  for (auto id : array) {
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success) {
      char ibuffer[2048];

      glGetShaderInfoLog(id, 2048, NULL, ibuffer);
      auto infoLog = std::string(ibuffer);

      list.push_back({i, infoLog});
    }
    i++;
  }

  return list;
}

}; // namespace GL
