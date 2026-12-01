#version 460 core

in vec2 TexCoord;
in vec3 Normal;
out vec4 FragColor;

layout(location = 3) uniform sampler2D u_texture_slot;

void main() {
  vec4 TexA = texture(u_texture_slot, TexCoord);
  FragColor = vec4(TexA );
}
