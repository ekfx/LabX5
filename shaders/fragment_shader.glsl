#version 460 core

#define U_POINTS_SIZE 10

$ "shaders/shader_header.glsl" $
$ "shaders/shader_functions.glsl" $

in vec2 TexCoord;
in vec3 normal;
in vec3 frag_pos;
out vec4 FragColor;

layout(location = 4) uniform vec3 u_view_pos;

uniform PointLight u_points[U_POINTS_SIZE];
uniform SpotLight u_flash;
uniform DirectionalLight u_sun;
uniform LightingMap u_map;

void main() {
  vec3 final_color = vec3(0.0);
  Directions dir;  
  Maps map;

  map.map_diffuse = texture(u_map.diffuse, (TexCoord * vec2(1.0, 1.0)) + vec2(-0.0, 0.0));
  map.map_diffuse = (map.map_diffuse - 0.5) * 5.0 + 0.5;
  map.map_specular = texture(u_map.specular, (TexCoord * vec2(1.0, 1.0)) + vec2(-0.0, 0.0));
  map.shininess = u_map.shininess;

  dir = calculate_directions(vec4(u_sun.direction, 0.0), frag_pos, u_view_pos, normal);
  final_color += directional_light(u_sun, map, dir);

  for (int i = 0; i < U_POINTS_SIZE; i++) {
    dir = calculate_directions(vec4(u_points[i].position, 1.0), frag_pos, u_view_pos, normal);
    final_color += point_light(u_points[i], map, dir);
  }

  dir = calculate_directions(vec4(u_flash.position, 1.0), frag_pos, u_view_pos, normal);
  final_color += spot_light(u_flash, map, dir);

  FragColor = vec4(final_color, 1.0f);
}
