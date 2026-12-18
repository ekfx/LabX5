#version 460 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTex;

layout(std430, binding = 0) buffer buf {
  mat4 model[10];
  //float offset[10];
} bufi;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 aColor;

void main() {
  //gl_Position = projection * view * model * vec4(aPos, 1.0);
  gl_Position = projection * view * bufi.model[gl_InstanceID] * vec4(aPos, 1.0);
  //gl_Position = uniform_2 * uniform_1 * uniform_0 * vec4(aPos, 1.0);
  aColor = mat3(bufi.model[gl_InstanceID]) * aPos;
}
