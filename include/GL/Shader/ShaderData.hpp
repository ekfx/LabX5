#pragma once

#include <glad/glad.h>
#include <string>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "Utility.hpp"
#include <iostream>

inline size_t UNIFORM_COUNTER = 0;

namespace GL {
template<class T>
struct Uniform {
  std::string identifier;
  GLint       location;
  T           value;
  Uniform(const std::string& identifier_) : identifier(identifier_) {}
  Uniform() { 
    identifier = std::string("uniform_") + std::to_string(UNIFORM_COUNTER); 
    std::cerr << "WARNING: An uniform was not setted an identifier! It's default identifier is " << identifier << "." << std::endl;
    UNIFORM_COUNTER++; 
  }
  void operator=(const T& value_) {
    value = value_;
    //return *this;    
  }
};

template<class T>
struct Constant { // constant location
  GLint location;
  T     value;

  Constant(GLint loc) : location(loc) {}
  Constant() {};
};

// I will let this with glm, because therent any chance of that be different than vec3 and float.
// Soon I will create a simple concept to require classes that have xyz, xyzw and others.
struct Material {
  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> ambient, diffuse, specular;
  GL::Uniform<float> shininess;

  void UpdateNames() {
    ambient.identifier    = identifier + '.' + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + '.' + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + '.' + std::string(Identifier(^^specular));
    shininess.identifier  = identifier + '.' + std::string(Identifier(^^shininess));
  }
};

struct Light {
  // a practical light only uses color and intensity

  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> position, direction;  // position or direction
  GL::Uniform<glm::vec3> ambient, diffuse, specular;
  GL::Uniform<float> constant, linear, quadratic, cutOff, cutIn;

  void UpdateNames() {
    position.identifier   = identifier + '.' + std::string(Identifier(^^position));
    direction.identifier  = identifier + '.' + std::string(Identifier(^^direction));
    ambient.identifier    = identifier + '.' + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + '.' + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + '.' + std::string(Identifier(^^specular));

    constant.identifier   = identifier + '.' + std::string(Identifier(^^constant));
    linear.identifier     = identifier + '.' + std::string(Identifier(^^linear));
    quadratic.identifier  = identifier + '.' + std::string(Identifier(^^quadratic));
    cutOff.identifier     = identifier + '.' + std::string(Identifier(^^cutOff));
    cutIn.identifier      = identifier + '.' + std::string(Identifier(^^cutIn));
  }
};

struct DirectionalLight {

  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> direction; 
  GL::Uniform<glm::vec3> ambient, diffuse, specular;
  GL::Uniform<float> cutOff, cutIn;

  void UpdateNames() {
    direction.identifier  = identifier + '.' + std::string(Identifier(^^direction));
    ambient.identifier    = identifier + '.' + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + '.' + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + '.' + std::string(Identifier(^^specular));
    cutOff.identifier     = identifier + '.' + std::string(Identifier(^^cutOff));
    cutIn.identifier      = identifier + '.' + std::string(Identifier(^^cutIn));
  }
};

struct PointLight {

  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> position;
  GL::Uniform<glm::vec3> ambient, diffuse, specular;
  GL::Uniform<float> constant, linear, quadratic;

  void UpdateNames(int index = -1) {
    position.identifier   = identifier + ((index != -1) ? ("[" + std::to_string(index) + "]" + ".") : (".")) + std::string(Identifier(^^position));
    ambient.identifier    = identifier + ((index != -1) ? ("[" + std::to_string(index) + "]" + ".") : (".")) + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + ((index != -1) ? ("[" + std::to_string(index) + "]" + ".") : (".")) + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + ((index != -1) ? ("[" + std::to_string(index) + "]" + ".") : (".")) + std::string(Identifier(^^specular));
    constant.identifier   = identifier + ((index != -1) ? ("[" + std::to_string(index) + "]" + ".") : (".")) + std::string(Identifier(^^constant));
    linear.identifier     = identifier + ((index != -1) ? ("[" + std::to_string(index) + "]" + ".") : (".")) + std::string(Identifier(^^linear));
    quadratic.identifier  = identifier + ((index != -1) ? ("[" + std::to_string(index) + "]" + ".") : (".")) + std::string(Identifier(^^quadratic));
  }
};

struct SpotLight {
  std::string identifier; // instance identifier
  GL::Uniform<glm::vec3> position, direction;  // position or direction
  GL::Uniform<glm::vec3> ambient, diffuse, specular;
  GL::Uniform<float> constant, linear, quadratic, cutOff, cutIn;

  void UpdateNames() {
    position.identifier   = identifier + '.' + std::string(Identifier(^^position));
    direction.identifier  = identifier + '.' + std::string(Identifier(^^direction));
    ambient.identifier    = identifier + '.' + std::string(Identifier(^^ambient));
    diffuse.identifier    = identifier + '.' + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + '.' + std::string(Identifier(^^specular));

    constant.identifier   = identifier + '.' + std::string(Identifier(^^constant));
    linear.identifier     = identifier + '.' + std::string(Identifier(^^linear));
    quadratic.identifier  = identifier + '.' + std::string(Identifier(^^quadratic));
    cutOff.identifier     = identifier + '.' + std::string(Identifier(^^cutOff));
    cutIn.identifier      = identifier + '.' + std::string(Identifier(^^cutIn));
  }
};


struct LightingMap {
  std::string identifier; // instance identifier
  GL::Uniform<int>        diffuse, specular;  // sampler2D
  GL::Uniform<float>      shininess;

  void UpdateNames() {
    diffuse.identifier    = identifier + '.' + std::string(Identifier(^^diffuse));
    specular.identifier   = identifier + '.' + std::string(Identifier(^^specular));
    shininess.identifier  = identifier + '.' + std::string(Identifier(^^shininess));
  }};


} // namespace GL
