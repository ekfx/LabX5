#version 460 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTex;

layout(std430, binding = 0) buffer buf {
  mat4 model[];
} bufi;

uniform mat4 uniform_0;
uniform mat4 uniform_1;
uniform mat4 uniform_2;

void main() {
  gl_Position = uniform_2 * uniform_1 * bufi.model[gl_InstanceID] * vec4(aPos, 1.0);
  //gl_Position = uniform_2 * uniform_1 * uniform_0 * vec4(aPos, 1.0);
}
