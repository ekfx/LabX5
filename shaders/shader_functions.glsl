float attenuationCalc(Light light, float dist) {
  return 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
}

float flashlightCalc(Light light, vec3 lightDir) {
  float flashlight = dot(lightDir, -light.direction);
  return smoothstep(light.cutIn, light.cutOff, flashlight);
}

vec3 diffuseCalc(Light light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(Light light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

// SpotLight
float attenuationCalc(SpotLight light, float dist) {
  return 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
}

float flashlightCalc(SpotLight light, vec3 lightDir) {
  float flashlight = dot(lightDir, -light.direction);
  return smoothstep(light.cutIn, light.cutOff, flashlight);
}

vec3 diffuseCalc(SpotLight light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(SpotLight light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

// DirectionalLight

float flashlightCalc(DirectionalLight light, vec3 lightDir) {
  float flashlight = dot(lightDir, -light.direction);
  return smoothstep(light.cutIn, light.cutOff, flashlight);
}

vec3 diffuseCalc(DirectionalLight light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(DirectionalLight light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

// PointLight

float attenuationCalc(PointLight light, float dist) {
  return 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
}

vec3 diffuseCalc(PointLight light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(PointLight light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

//////////////////////////////////////////////////////////////////////////////////////////

vec3 directional_light(DirectionalLight light, Maps maps, Directions dir) {
  vec4 diffuse;
  vec4 specular;
  vec4 ambient;

  // ambient light
  ambient = maps.map_diffuse * 0.1;

  // diffuse light
  diffuse = (max(dot(dir.light_dir, dir.normal), 0.0)) * vec4(light.diffuse, 1.0);

  // specular light
  specular = pow(max(dot(dir.reflect_dir, dir.view_dir), 0.0), maps.shininess) * vec4(light.specular, 1.0);

  return vec3(ambient + diffuse + specular);
}

vec3 point_light(PointLight light, Maps maps, Directions dir) {
  vec4 diffuse;
  vec4 specular;
  vec4 ambient;
  float attenuation;

  // attenuation
  float dist = distance(dir.frag_pos, light.position);
  attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));

  // ambient light
  ambient = vec4(light.ambient, 1.0);

  // diffuse light
  diffuse = (max(dot(dir.light_dir, dir.normal), 0.0)) * vec4(light.diffuse, 1.0);

  // specular light
  specular = pow(max(dot(dir.reflect_dir, dir.view_dir), 0.0), maps.shininess) * vec4(light.specular, 1.0);

  ambient *= maps.map_diffuse;
  diffuse *= attenuation * maps.map_diffuse;
  specular *= attenuation * maps.map_specular;

  return vec3(ambient + diffuse + specular);
}

vec3 spot_light(SpotLight light, Maps maps, Directions dir) {
  vec4 diffuse;
  vec4 specular;
  vec4 ambient;
  float attenuation;
  float flashlight;

  // attenuation
  float dist = distance(dir.frag_pos, light.position);
  attenuation = 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
  //attenuation = 1.0;

  // flashlight
  float dotv = dot(dir.light_dir, -light.direction);
  flashlight = smoothstep(light.cutIn, light.cutOff, dotv);
 
  // ambient light
  ambient = vec4(light.ambient, 1.0);

  // diffuse light
  diffuse = (max(dot(dir.light_dir, dir.normal), 0.0)) * vec4(light.diffuse, 1.0);

  // specular light
  specular = pow(max(dot(dir.reflect_dir, dir.view_dir), 0.0), maps.shininess) * vec4(light.specular, 1.0);

  ambient *= maps.map_diffuse;
  diffuse *= flashlight * attenuation * maps.map_diffuse;
  specular *= flashlight * attenuation * maps.map_specular;

  return vec3(ambient + diffuse + specular);
}


Directions calculate_directions(vec4 light_position, vec3 frag_pos, vec3 view_pos, vec3 normal) {
  Directions dir;
  if (light_position.w != 0.0)
    dir.light_dir = normalize(vec3(light_position) - frag_pos);
  else
    dir.light_dir = normalize(vec3(-light_position));

  dir.reflect_dir = reflect(-dir.light_dir, normal);
  dir.view_dir = normalize(view_pos - frag_pos);
  dir.normal = normal;
  dir.view_pos = view_pos;
  dir.frag_pos = frag_pos;
  return dir;
}
