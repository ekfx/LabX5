#version 460 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTex;

layout(location = 0) uniform mat4 u_model;
layout(location = 1) uniform mat4 u_view;
layout(location = 2) uniform mat4 u_projection;

out vec3 normal;
out vec2 TexCoord;
out vec3 frag_pos;

/*
layout(std430, binding = 5) buffer b_models {
  mat4 model;
  float offset;
};
*/

void main() {
  gl_Position = u_projection * u_view * u_model * vec4(aPos, 1.0);
  frag_pos = vec3(u_model * vec4(aPos, 1.0));
  normal = normalize(aNormal);
  TexCoord = aTex;
}
