#include "LabX5.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitInterface() {}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitShaders() {
  GL::ShaderObject Vertex(GL_VERTEX_SHADER, "shaders/vertex_shader.glsl");
  GL::ShaderObject Fragment(GL_FRAGMENT_SHADER, "shaders/fragment_shader.glsl");
  
  if (Vertex.Log() != ERR::SUCCESS) Log::errf(Vertex.Log(), Vertex.Info());
  if (Fragment.Log() != ERR::SUCCESS) Log::errf(Fragment.Log(), Fragment.Info());

  s_global.Attach(Vertex);
  s_global.Attach(Fragment);
  auto log = s_global.Link(); 
  s_global.Detach(Vertex);
  s_global.Detach(Fragment);

  if (log != ERR::SUCCESS) Log::errf(log, s_global.Info());
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitBuffers() {
  a_cube.Bind();
    b_cube.Bind();
    b_cube.Data(sizeof(CUBE), CUBE, GL_STATIC_DRAW, 8);
    b_cube.Pointer(3, 0);
    b_cube.Pointer(3, 3);
    b_cube.Pointer(2, 6);
  a_cube.Unbind();
    b_cube.Unbind();

  a_flat.Bind();
    b_flat.Bind();
    b_flat.Data(sizeof(FLAT), FLAT, GL_STATIC_DRAW, 8);
    b_cube.Pointer(3, 0); // position
    b_cube.Pointer(3, 3); // normal
    b_cube.Pointer(2, 6); // uv
    e_flat.SetTarget(GL_ELEMENT_ARRAY_BUFFER);
    e_flat.Bind();
    e_flat.Data(sizeof(e_FLAT), e_FLAT, GL_STATIC_DRAW);
  a_flat.Unbind();
    b_flat.Unbind();
    e_flat.Unbind();

  std::vector<glm::vec3> v_sphere;
  i_sphere = GenerateSphere(v_sphere, 15, 15, glm::vec3(0.5f));
  a_sphere.Bind();
    b_sphere.Bind();
    b_sphere.Data(sizeof(glm::vec3) * v_sphere.size(), &v_sphere[0], GL_STATIC_DRAW, 9);
    b_sphere.Pointer(3, 0); // position
    b_sphere.Pointer(3, 3); // Normal
    b_sphere.Pointer(3, 6); // UV

    e_sphere.SetTarget(GL_ELEMENT_ARRAY_BUFFER);
    e_sphere.Bind();
    e_sphere.Data(sizeof(i_sphere), &i_sphere[0], GL_STATIC_DRAW);
  a_sphere.Unbind();
    b_sphere.Unbind();
    e_sphere.Unbind();
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

std::pair<GLuint, int> LabX5::LoadTexture2D(const std::string& path) {
  static int i;
  GL::Image img(path);
  if (img.log != ERR::SUCCESS) Log::err(img.log);

  GL::Texture texture;
  texture.Generate(GL_TEXTURE_2D, GL_TEXTURE0 + i, 0, img);
  if (texture.Log() != ERR::SUCCESS) Log::err(texture.Log());

  i++;
  return {texture.MoveID(), GL_TEXTURE0 + i};
}

void LabX5::InitTextures() {
  // Warning:
  // I know there's a better way to do it voiding to creating multiple
  // textures and without the limit of 16 slots, but this is because I
  // don't know yet how to use UV to move the offset and use multiple
  // textures in one image.

  t_floor.ChangeID(LoadTexture2D("assets/light.png"));
  t_wall.ChangeID(LoadTexture2D("assets/sbs_horror_texture_pack265x256/Floor/Horror_Floor_12-256x256.png"));
  t_bullet.ChangeID(LoadTexture2D("assets/sbs_horror_texture_pack265x256/Wall/Horror_Wall_09-256x256.png"));
  t_enemie.ChangeID(LoadTexture2D("assets/bullet.png"));
  t_light.ChangeID(LoadTexture2D("assets/meat.png"));
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitCardData() {
  glEnable(GL_MULTISAMPLE);
  glEnable(GL_DEPTH_TEST);
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);


  ///////////////////////////////////////////////////
  /// Creation

  u_model.location = GL::MODEL;
  u_view.location = GL::VIEW;
  u_projection.location = GL::PROJECTION;
  u_texture_slot.location = GL::TEXTURE_SLOT;
  u_view_pos.location = GL::VIEWER_POSITION;

  for (size_t i = 0; i < LIGHT::U_POINTS_SIZE; i++) {
    u_points[i].identifier = Identifier(^^u_points);
    u_points[i].UpdateNames(i);
    s_global.GetStructure(u_points[i]);
  }

  u_flash.identifier = Identifier(^^u_flash);
  u_flash.UpdateNames();
  s_global.GetStructure(u_flash);

  u_sun.identifier = Identifier(^^u_sun);
  u_sun.UpdateNames();
  s_global.GetStructure(u_sun);

  u_map.identifier = Identifier(^^u_map);
  u_map.UpdateNames();
  s_global.GetStructure(u_map);

  /////////////////////////////////////////////////
  ///Defining

  std::random_device rd{};
  std::mt19937 mt{rd()};
  std::uniform_real_distribution<float> r(GLOBAL::FRONT, GLOBAL::BACK);

  for (size_t i = 0; i < LIGHT::U_POINTS_SIZE; i++) {
    u_points[i].position.value = glm::vec3(r(mt), r(mt), r(mt));
    u_points[i].ambient.value = glm::vec3(0.0f);
    u_points[i].diffuse.value = glm::vec3(1.0f);
    u_points[i].specular.value = glm::vec3(1.0f);
    u_points[i].constant.value = 1.0f;
    u_points[i].linear.value = 0.07f;
    u_points[i].quadratic.value = 0.014f;
  }

  u_flash.position.value = player.camera.GetPosition();
  u_flash.direction.value = player.camera.GetDirection();
  u_flash.ambient.value = glm::vec3(0.0f);
  u_flash.diffuse.value = glm::vec3(1.0f);
  u_flash.specular.value = glm::vec3(1.0f);
  u_flash.constant.value = 0.1f;
  u_flash.linear.value = 0.14f;
  u_flash.quadratic.value = 0.07f; 
  u_flash.cutOff.value = 0.675;
  u_flash.cutIn.value = 0.65;

  u_sun.direction.value = glm::vec3(0.0f, -1.0f, 0.0f);
  u_sun.ambient.value = glm::vec3(0.1f);
  u_sun.diffuse.value = glm::vec3(1.0f);
  u_sun.specular.value = glm::vec3(1.0f);
  u_sun.cutOff.value = cos(359.0f);
  u_sun.cutIn.value = cos(359.0f);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////


void LabX5::InitData() {
  std::vector<std::pair<std::string, std::string>> setting_global;
  if (GLOBAL::GLOBAL_PATH != "null") 
    setting_global = Init::ParseFile(GLOBAL::GLOBAL_PATH);
  else
    CloseApplication();

  for (const auto& pair : setting_global) {
    init_paths.push_back(pair.first);
  }

  auto setting_bullets = Init::MapFile(init_paths[GLOBAL::BULLET_PATH]);
  bullets.Initialize(setting_bullets);

  auto setting_enemies = Init::MapFile(init_paths[GLOBAL::ENEMY_PATH]);
  enemies.Initialize(setting_enemies);

  auto setting_player = Init::MapFile(init_paths[GLOBAL::PLAYER_PATH]);
  player.Initialize(setting_player);

  auto setting_objects = Init::ParseFile(init_paths[GLOBAL::OBJECT_PATH]);
  objects.Initialize(setting_objects);
  for (int i = GLOBAL::FRONT; i < GLOBAL::BACK; i++) {
    for (int j = GLOBAL::FRONT; j < GLOBAL::BACK; j++) {
      floor.models.push_back({glm::translate(glm::mat4(1.0f), glm::vec3(i, GLOBAL::BOTTOM, j))});
      floor.models[floor.models.size() - 1].should_render = true;
    }
  }

  GLOBAL::GLOBAL_PATH = init_paths[GLOBAL::NEXT_GAME];
  GLOBAL::LEVEL_CHANGER = to_vec3(init_paths[GLOBAL::LEVEL_SPOT]);

  playing = true;
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitPack() {
  /*
  int n_total_tex = 2;
  int k = 0;
  float offset = (1.0f / n_total_tex) * k * -1.0f;

  auto buffer_size = enemies.instances.size() + objects.models.size() + floor.models.size();
  ssbo_data.resize(buffer_size);
  std::cout << "Buffer Size: " << ssbo_data.size() << std::endl;
  std::cout << "Struct alignment: " << alignof(Pack) << std::endl;
  std::cout << "Size of the Buffer: " << buffer_size * sizeof(Pack) << " bytes" << std::endl;
  
  ssbo_enemies = 0;
  int j = 0;
  k++;
  offset = (1.0f / n_total_tex) * k * -1.0f;
  for (int i = j; i < enemies.instances.size() + j; i++) {
    ssbo_data[i].model = glm::translate(glm::mat4(1.0f), enemies.instances[i].pos);
    ssbo_data[i].offset = offset;
    j = (i == enemies.instances.size() + j - 1) ? i : 0;
  }

  ssbo_objects = j;
  k++;
  offset = (1.0f / n_total_tex) * k * -1.0f;
  for (int i = j; i < objects.models.size() + j; i++) {
    ssbo_data[i].model = objects.models[i].model;
    ssbo_data[i].offset = offset;
    j = (i == objects.models.size() + j - 1) ? i : 0;
  }

  ssbo_floor = j;
  k++;
  offset = (1.0f / n_total_tex) * k * -1.0f;
  for (int i = j; i < floor.models.size() + j; i++) {
    ssbo_data[i].model = floor.models[i].model;
    ssbo_data[i].offset = offset;
    j = (i == floor.models.size() + j - 1) ? i : 0;
  }

  ssbo.SetTarget(GL_SHADER_STORAGE_BUFFER);
  ssbo.Bind();
    ssbo.Data(ssbo_data.size(), &ssbo_data[0], GL_DYNAMIC_DRAW);
    ssbo.BindBase(5);
  ssbo.Unbind();
  */
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Initialize() {
  glfwSetInputMode(GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  glfwSwapInterval(0);
  InitData();
  InitInterface();
  InitShaders();
  InitBuffers();
  InitTextures();
  InitCardData();
  InitPack();
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Input(Keyboard& keyboard, Mouse& mouse, float frametime) {


  if (keyboard.GetKey(GLFW_KEY_P)) {
    viewing = false;
    playing = true;
  }

  if (keyboard.GetKey(GLFW_KEY_O)) {
    viewing = true;
    playing = false;
  }

  if (viewing) {
    if (mouse.GetButton(GLFW_MOUSE_BUTTON_RIGHT)) {c_global.InCursor(mouse.GetPositionX(), mouse.GetPositionY()); }
    if (keyboard.GetKey(GLFW_KEY_W))          {c_global.InMove(FORWARD, frametime);}
    if (keyboard.GetKey(GLFW_KEY_A))          {c_global.InMove(LEFT, frametime); }
    if (keyboard.GetKey(GLFW_KEY_S))          {c_global.InMove(BACKWARD, frametime);}
    if (keyboard.GetKey(GLFW_KEY_D))          {c_global.InMove(RIGHT, frametime);}
    if (keyboard.GetKey(GLFW_KEY_Q))          {c_global.InMove(DOWN, frametime);}
    if (keyboard.GetKey(GLFW_KEY_E))          {c_global.InMove(UP, frametime);}
    if (keyboard.GetKey(GLFW_KEY_LEFT_SHIFT)) {c_global.SetSpeed(FASTER);} 
    else                                      {c_global.SetSpeed(DEFAULT);}
  }
  if (playing) {
    player.camera.InCursor(mouse.GetPositionX() + cos(sin(glfwGetTime() * 5.0f)) * 2.0f, mouse.GetPositionY() + cos(glfwGetTime() * 5.0f) * 2.0f);
    
    if (keyboard.GetKey(GLFW_KEY_W)){
      player.dir += (player.camera.GetDirection() * glm::vec3(1.0f, 0.0f, 1.0f)) * player.speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_A)){
      player.dir -= glm::normalize(glm::cross(player.camera.GetDirection(), player.camera.GetUp())) * player.speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_S)){
      player.dir -= (player.camera.GetDirection() * glm::vec3(1.0f, 0.0f, 1.0f)) * player.speed * frametime;
    } 
    if (keyboard.GetKey(GLFW_KEY_D)){
      player.dir += glm::normalize(glm::cross(player.camera.GetDirection(), player.camera.GetUp())) * player.speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_R)){
      player.last_recharge = glfwGetTime();
    } 

    if (keyboard.GetKey(GLFW_KEY_LEFT_SHIFT)) {
      player.camera.InCursor(mouse.GetPositionX() + cos(sin(glfwGetTime() * 20.0f)) * 5.0f, mouse.GetPositionY() + cos(glfwGetTime() * 20.0f) * 5.0f);
      player.speed = PLAYER::SPEED_FASTER;
    } else {
      player.speed = PLAYER::SPEED_DEFAULT;
    }

    if (mouse.GetButton(GLFW_MOUSE_BUTTON_LEFT) && (glfwGetTime() - player.last_fire >= BULLET::FIRE_INTERVAL) && (glfwGetTime() - player.last_recharge >= PLAYER::RECHARGE_INTERVAL)) {
      bullets.Shoot(player.pos, player.camera.GetDirection());
      player.last_fire = glfwGetTime();
      player.fired_bullets++;
    } 
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::ProcessingEnemies(float frametime) {

  for (auto& e : enemies.instances) {
    if (e.active) {
      ENEMY::UpdatePosition(e, frametime);

      CutOffVision(player.camera.GetPosition(), player.camera.GetDirection(), e.pos, e.should_render);
      
      if (ENEMY::UpdateTarget(e, player.pos) && glfwGetTime() - e.last_fired >= BULLET::FIRE_INTERVAL) {
        bullets.Shoot(e.pos, e.dir);
        e.last_fired = glfwGetTime();
        e.speed = ENEMY::SPEED;
      } else if (IsSeeing(e.pos, e.dir, player.pos, ENEMY::FOV) && !IsSeeing(player.pos,player.camera.GetDirection(), e.pos, PLAYER::PLAYER_FOV)) {
        e.speed = ENEMY::SPEED_FASTER;
      } else if (glm::distance(e.pos, player.pos) <= ENEMY::DISTANCE_OUT) {
        e.speed = ENEMY::SPEED_FASTER * -1.0f;
      } else {
        e.speed = ENEMY::SPEED_SLOWER;
      }
      
      // makes walk and collision
      for (auto& o : objects.properties) {
        if (Collides({e.pos, GLOBAL::ENTITY_SIZE},{o.pos, o.size})) {
          ENEMY::UpdateCollisionBehavior(e, frametime);
        }
      } 

      if (CollideBounds(e.pos)) {
        ENEMY::UpdateCollisionBehavior(e, frametime);
      }

      ENEMY::UpdateLife(e);
    } else {
      ENEMY::UpdateRenderState(e, false);
    }
  }

  

  //glBufferSubData(ssbo.GetTarget(), ssbo_enemies, enemies.instances.size(), &enemies)
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::ProcessingBullets(float frametime) {
  for (auto& b : bullets.instances) {
    if (b.active) {
      BULLET::UpdatePosition(b, frametime);
      CutOffVision(player.camera.GetPosition(), player.camera.GetDirection(), b.pos, b.should_render);

      // deactives if collide with a object
      for (auto& o : objects.properties) {
        if (Collides({b.pos, BULLET::SIZE},{o.pos, o.size * 0.5f})) {
          BULLET::UpdateState(b, false);
        }
      }

      // decrease enemy player.life if got fired
      for (auto& e : enemies.instances) {
        if (Collides({e.pos, GLOBAL::ENTITY_SIZE},{b.pos, BULLET::SIZE})) {
          e.life -= BULLET::DAMAGE;
          BULLET::UpdateState(b, false);
        }
      }

      // Decrease player player.life if got fired
      if(Collides({player.pos, player.size}, {b.pos, BULLET::SIZE})) {
        player.life -= BULLET::DAMAGE * PLAYER::ARMOR_DAMAGE_MULTIPLIER;
        BULLET::UpdateState(b, false);
      }

      // makes the bullet inactive if go out the bounds
      if (CollideBounds(b.pos))  {
        BULLET::UpdateState(b, false);
      }
    } 
  }  
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::ProcessingPlayer(float frametime) {
  if (playing) {
    /*
     *  Idea: use the player direction vector to trace a ray
     *  and find the block and delete it like Minecraft.
     * */      

    for (auto& o : objects.properties) {
      if (Collides({player.pos, player.size}, {o.pos, o.size * 0.5f})) {
        player.pos -= player.dir * PHYSICS::COLLISION_MULTIPLIER * frametime;
      } 
    } 

    player.camera.Update(GetAspectRatio());
    u_view.value = player.camera.GetView();
    u_projection.value = player.camera.GetProjection();
    player.Process(frametime);
    u_view_pos.value = player.camera.GetPosition();
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Processing(float frametime) {
  for (auto& s : floor.models) {
    CutOffVision(player.camera.GetPosition(), player.camera.GetDirection(), glm::vec3(s.model[3][0], s.model[3][1], s.model[3][2]), s.should_render);
  }

  if (Collides({player.pos, GLOBAL::ENTITY_SIZE}, {GLOBAL::LEVEL_CHANGER, glm::vec3(1.0f)})) {
    CloseLoop();
  }

  ProcessingEnemies(frametime);
  ProcessingBullets(frametime);
  ProcessingPlayer(frametime);

  if (viewing) {
    c_global.Update(GetAspectRatio());
    u_view.value = c_global.GetView();
    u_projection.value = c_global.GetProjection();
    u_view_pos.value = c_global.GetPosition();
  }

  u_model.value = glm::mat4(1.0f);
  u_flash.position.value = player.camera.GetPosition();
  u_flash.direction.value = player.camera.GetDirection() + glm::vec3(0.0f, glm::abs((float)sin(glfwGetTime()) * 15.0f * frametime), 0.0f);

  
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Rendering() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Rendering the floor
  s_global.Use();
  for (int i = 0; i < LIGHT::U_POINTS_SIZE; i++) Log::err(s_global.SetStructure(u_points[i]));
  Log::err(s_global.SetStructure(u_flash));
  Log::err(s_global.SetStructure(u_sun));
  Log::err(s_global.SetUniform(u_view_pos));
  Log::err(s_global.SetStructure(u_map));
  Log::err(s_global.SetStructure(u_map));
  Log::err(s_global.SetUniform(u_view));
  Log::err(s_global.SetUniform(u_projection)); 


  a_cube.Bind();

  //a_flat.Bind();
  // floor
  t_floor.Bind();
  t_floor.Activate();
  u_map.diffuse.value = u_map.specular.value = t_floor.Slot();
  u_map.shininess.value = 64.0f;
  //glDrawArraysInstanced(GL_TRIANGLES, 0, ssbo_data.size() * 3, ssbo_data.size());
  Log::err(s_global.SetStructure(u_map));
  for (auto& member : floor.models) {
    if (member.should_render) {
      u_model.value = member.model;
      Log::err(s_global.SetUniform(u_model));
      glDrawArrays(GL_TRIANGLES, 0, 36);
    }
  }

  //a_flat.Unbind();

  // Rendering the objects
  t_wall.Bind();
  t_wall.Activate();
  u_map.diffuse.value = u_map.specular.value = t_wall.Slot();
  u_map.shininess.value = 4.0f;
  Log::err(s_global.SetStructure(u_map));
  for (auto& o : objects.models) {
    u_model.value = o.model;
    Log::err(s_global.SetUniform(u_model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }

  u_model.value = glm::translate(glm::mat4(1.0f), GLOBAL::LEVEL_CHANGER);
  Log::err(s_global.SetUniform(u_model));
  glDrawArrays(GL_TRIANGLES, 0, 36);

  // Rendering enemie
  t_enemie.Bind();
  t_enemie.Activate();
  u_map.diffuse.value = u_map.specular.value = t_enemie.Slot();
  u_map.shininess.value = 16.0f;
  Log::err(s_global.SetStructure(u_map));
  for (auto& e : enemies.instances) {
    if (e.should_render) {
      u_model.value = glm::translate(glm::mat4(1.0f), e.pos);
      u_model.value = glm::scale(u_model.value, GLOBAL::ENTITY_SIZE);
      Log::err(s_global.SetUniform(u_model));
      glDrawArrays(GL_TRIANGLES, 0, 36);
    }
  }

  // Draw player
  t_enemie.Unbind();
  if (viewing) {
    u_model.value = glm::translate(glm::mat4(1.0f), (player.head + player.foot) * 0.5f);
    u_model.value = glm::scale(u_model.value, glm::vec3(0.5f, player.head.y - player.foot.y, 0.5f));
    Log::err(s_global.SetUniform(u_model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }

  // Rendering lights
  t_light.Bind();
  t_light.Activate();
  u_map.diffuse.value = u_map.specular.value = t_light.Slot();
  u_map.shininess.value = 16.0f;
  Log::err(s_global.SetStructure(u_map));
  for (int i = 0; i < LIGHT::U_POINTS_SIZE; i++) {
    u_model.value = glm::translate(glm::mat4(1.0f), u_points[i].position.value);
    Log::err(s_global.SetUniform(u_model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }


  // Draw reticle
  u_model.value = glm::translate(glm::mat4(1.0f), player.camera.GetPosition() + player.camera.GetDirection());
  u_model.value = glm::scale(u_model.value, glm::vec3(0.005f));
  Log::err(s_global.SetUniform(u_model));
  glDrawArrays(GL_TRIANGLES, 0, 36);

  a_cube.Unbind();

  a_sphere.Bind();
  // rendering bullets
  t_bullet.Bind();
  t_bullet.Activate();
  u_map.diffuse.value = u_map.specular.value = t_bullet.Slot();
  u_map.shininess.value = 128.0f;
  Log::err(s_global.SetStructure(u_map));
  for (auto& b : bullets.instances) {
    if (b.active) {
      u_model.value = glm::translate(glm::mat4(1.0f), b.pos);
      u_model.value = glm::scale(u_model.value, glm::vec3(0.35f));
      Log::err(s_global.SetUniform(u_model));
      glDrawElements(GL_TRIANGLES, i_sphere.size(), GL_UNSIGNED_INT, &i_sphere[0]);
    }
  }
  a_sphere.Unbind();
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Release() {
  a_cube.Destroy();
  b_cube.Destroy();
  s_global.Destroy();
  t_floor.Destroy();
  t_wall.Destroy();
  t_bullet.Destroy();
  t_enemie.Destroy();
  t_light.Destroy();

  bullets.instances.clear();
  enemies.instances.clear();
  objects.models.clear();
  objects.properties.clear();
  floor.models.clear();
  floor.properties.clear();
}
