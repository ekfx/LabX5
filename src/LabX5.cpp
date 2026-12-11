#include "LabX5.hpp"

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitInterface() {
  hud.Start(GetWindow());
  hud.SetDisplay([&](){
    ImGui::Begin("HUD");
      ImGui::Text("Life: %f", life);
      ImGui::Text("Enemies: %d", (int)count);
      ImGui::Text("Ammo: %d/%d", (int)PLAYER::MAGAZINE_SIZE - (int)fired_bullets, (int)PLAYER::MAGAZINE_SIZE);
    ImGui::End();
  }, 250, 250, 0, 0);
}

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

  u_flash.position.value = c_player.GetPosition();
  u_flash.direction.value = c_player.GetFront();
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

  auto setting_global = Init::ParseFile("settings/global.ini");
  auto setting_enemies = Init::ParseFile("settings/enemies.ini");
  auto setting_player = Init::ParseFile("settings/player.ini");
  auto setting_bullets = Init::ParseFile("settings/bullets.ini");
  auto setting_world = Init::ParseFile("settings/world.ini");

  while (c_player.GetPosition().y < PLAYER::HEIGHT) {
    c_player.InMove(UP, 0.01f);
  }
  c_player.Set(SPEED, player_speed);
  c_player.GetPosition() -= glm::vec3(1000.0f, 0.0f, 1000.0f);
  player.head = c_player.GetPosition();
  player.foot = c_player.GetPosition() - glm::vec3(0.0f, player.head.y - PLAYER::HEIGHT, 0.0f);
  entity_player.size = glm::vec3(PLAYER::WIDTH / 2);
  life = PLAYER::MAX_LIFE;

  for (int i = GLOBAL::FRONT; i < GLOBAL::BACK; i++) {
    for (int j = GLOBAL::FRONT; j < GLOBAL::BACK; j++) {
      p_floor.push_back({glm::vec3(i, GLOBAL::BOTTOM, j)});
    }
  }

  Bullets.reserve(BULLET::MAXIMUM);
  for (size_t i = 0; i < BULLET::MAXIMUM; i++) {
    Bullets.push_back({});
  }
  
  World.reserve(WORLD::MAXIMUM);
  World.push_back({glm::vec3(10.0f, 5.0f, 0.0f), glm::vec3(0.5f, 5.0f, 10.0f)});
  World.push_back({glm::vec3(12.0f, 5.0f, 0.0f), glm::vec3(0.5f, 1.0f, 1.0f)});
  World.push_back({glm::vec3(-3.0f, 5.0f, 0.0f), glm::vec3(0.5f, 5.0f, 6.0f)});
  World.push_back({glm::vec3(0.0f, 10.0f, 0.0f), glm::vec3(10.0f, 0.5f, 10.0f)});
  World.push_back({glm::vec3(-10.0f, 5.0f, 0.0f), glm::vec3(0.5f, 5.0f, 10.0f)});
  World.push_back({glm::vec3(0.0f, 5.0f, 10.0f), glm::vec3(10.0f, 5.0f, 0.5f)});
  World.push_back({glm::vec3(0.0f, 5.0f, 5.0f), glm::vec3(5.0f, 5.0f, 0.5f)});
  World.push_back({glm::vec3(2.0f, 5.0f, -10.0f), glm::vec3(2.0f, 5.0f, 0.5f)});
  World.push_back({glm::vec3(7.0f, 5.0f, -10.0f), glm::vec3(2.0f, 5.0f, 0.5f)});
  World.push_back({glm::vec3(-7.0f, 5.0f, -10.0f), glm::vec3(2.0f, 5.0f, 0.5f)});

  std::random_device rd{};
  std::mt19937 mt{rd()};
  std::uniform_real_distribution<float> r(GLOBAL::FRONT + 15.0f, GLOBAL::BACK - 15.0f);
  Enemies.reserve(ENEMY::MAXIMUM);
  for (size_t i = 0; i < ENEMY::MAXIMUM; i++) {
    Enemies.push_back({glm::vec3(r(mt), 1.0f, r(mt)), glm::vec3(0.25f, 1.0f,0.25f), glm::vec3(sin(r(mt)), 0.0f, cos(r(mt))), true});
  }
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
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Input(Keyboard& keyboard, Mouse& mouse, float frametime) {
  if (keyboard.GetKey(GLFW_KEY_P)) {
    c_player.GetPosition() *= glm::vec3(0.0f, 1.0f, 0.0f);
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
    c_player.InCursor(mouse.GetPositionX() + cos(sin(glfwGetTime() * 5.0f)) * 2.0f, mouse.GetPositionY() + cos(glfwGetTime() * 5.0f) * 2.0f);
    
    if (keyboard.GetKey(GLFW_KEY_W)){
      player_dir += (c_player.GetFront() * glm::vec3(1.0f, 0.0f, 1.0f)) * player_speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_A)){
      player_dir -= glm::normalize(glm::cross(c_player.GetFront(), c_player.GetUp())) * player_speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_S)){
      player_dir -= (c_player.GetFront() * glm::vec3(1.0f, 0.0f, 1.0f)) * player_speed * frametime;
    } 
    if (keyboard.GetKey(GLFW_KEY_D)){
      player_dir += glm::normalize(glm::cross(c_player.GetFront(), c_player.GetUp())) * player_speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_R)){
      last_recharged = glfwGetTime();
    } 

    if (keyboard.GetKey(GLFW_KEY_LEFT_SHIFT)) {
      c_player.InCursor(mouse.GetPositionX() + cos(sin(glfwGetTime() * 20.0f)) * 5.0f, mouse.GetPositionY() + cos(glfwGetTime() * 20.0f) * 5.0f);
      player_speed = PLAYER::SPEED_FASTER;
    } else {
      player_speed = PLAYER::SPEED_DEFAULT;
    }
    
    if (keyboard.GetKey(GLFW_KEY_SPACE)) {
      if (c_player.GetPosition().y - PLAYER::HEIGHT <= PLAYER::JUMP_MARGIN && (glfwGetTime() - last_jump >= PLAYER::JUMP_INTERVAL)) {
        jump_power += PLAYER::JUMP_INCREMENT;
        last_jump = glfwGetTime();
      }
    }

    if (mouse.GetButton(GLFW_MOUSE_BUTTON_LEFT) && (glfwGetTime() - last_fired >= BULLET::FIRE_INTERVAL) && (glfwGetTime() - last_recharged >= PLAYER::RECHARGE_INTERVAL)) {
      for (auto& b : Bullets) {
        if (b.active == false) {
          b.pos = c_player.GetPosition() - glm::vec3(0.0f, PLAYER::HEIGHT_ARM, 0.0f) + (c_player.GetFront());
          b.dir = c_player.GetFront();
          b.active = true;
          last_fired = glfwGetTime();
          fired_bullets++;
          break;
        }
      }
    }

    if (mouse.GetButton(GLFW_MOUSE_BUTTON_RIGHT)) {
      if (zoom >= CAMERA::FOV_ZOOM) zoom -= CAMERA::FOV_ZOOM * 5.0f * frametime;
      c_player.Set(CAMERA::FOV, zoom);
    } else {
      if (zoom < CAMERA::FOV) zoom += CAMERA::FOV * 5.0f * frametime;
      c_player.Set(CAMERA::FOV, zoom);
    }
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::ProcessingEnemies(float frametime) {
  //////////////////////////////////
  /// Enemies Processing
  count = 0;

  for (auto& e : enemies) {
    if (e.active) {
      e.pos += e.dir * ENEMY::SPEED * frametime;
      CutOffVision(c_player.GetPosition(), c_player.GetFront(), e.pos, e.should_render);
      count++;

      if (IsInsideVision(e.pos, e.dir, c_player.GetPosition(), ENEMY::FOV) && glm::distance(c_player.GetPosition(), e.pos) <= ENEMY::DISTANCE_ATTACK && glfwGetTime() - last_enemy_fire >= BULLET::FIRE_INTERVAL) {
        size_t i = FindInactive(Bullets);
        Bullets[i].pos = e.pos - glm::vec3(0.0f, PLAYER::HEIGHT_ARM, 0.0f) + e.dir;
        Bullets[i].dir = glm::normalize((c_player.GetPosition() - Bullets[i].pos) * glm::vec3(1.0f, 0.25f, 1.0f));
        Bullets[i].active = true;
        last_enemy_fire = glfwGetTime();

        // put player as the direction
        e.dir = glm::normalize((c_player.GetPosition() - e.pos) * glm::vec3(1.0f, 0.25f, 1.0f));
      }

      // makes walk and collision
      for (auto& o : World) {
        if (Collides(e,o)) {
          e.dir *= -0.8f;
        }

        if (Collides(entity_player,o)) {
          c_player.GetPosition() -= player_dir * PHYSICS::COLLISION_MULTIPLIER;
        } 
      } 
      // deactives if lifes equal zero
      if (e.life <= 0.0f) {
        e.active = false;
        e.should_render = false;
      }
    }
    
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::ProcessingBullets(float frametime) {
  for (auto& b : bullets) {
    if (b.active) {
      b.pos += b.dir * BULLET::SPEED * frametime;

      // deactives if collide with a object
      for (auto& o : World) {
        if (Collides(b,o)) {
          b.active = false;
        }
      }

      // decrease enemy life if got fired
      for (auto& e : enemies) {
        if (Collides({e.pos, GLOBAL::ENTITY_SIZE},{b.pos, BULLET::SIZE})) {
          e.life -= BULLET::DAMAGE;
        }
      }

      // Decrease player life if got fired
      if(Collides(entity_player, {b.pos, BULLET::SIZE})) {
        life -= BULLET::DAMAGE * PLAYER::ARMOR_DAMAGE_MULTIPLIER;
      }

      // makes the bullet inactive if go out the bounds
      if (CollideBounds(b.pos))  {
        b.active = false;
      }
    } 
  }

  if (fired_bullets >= PLAYER::MAGAZINE_SIZE) {
    fired_bullets = 0;
    size_t a = 0;
    last_recharged = a-1;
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

    c_player.GetPosition() += player_dir;
    player_dir = glm::vec3(0.0f);

    if (CollideBounds(c_player.GetPosition())) {
      c_player.GetPosition() -= player_dir * PHYSICS::COLLISION_MULTIPLIER;
    }

    // updates all matrices
    c_player.Update(GetAspectRatio());
    u_view.value = c_player.GetView();
    u_projection.value = c_player.GetProjection();

    // calculates head's and foot's player
    player.head = c_player.GetPosition();
    player.foot = c_player.GetPosition();
    player.foot.y -= PLAYER::HEIGHT;

    // adds jump to position and gravity to jump power
    if (jump_power > 0.0f) {
      jump_power -= PHYSICS::GRAVITY * frametime;
      c_player.GetPosition().y += jump_power * frametime;
    }

    if (life <= 0.0f) {
      c_player.GetPosition() *= glm::vec3(0.0f, 1.0f, 0.0f);
      life = PLAYER::MAX_LIFE;
    }

    // adds gravity to player
    if (player.foot.y >= GLOBAL::BOTTOM) {
      c_player.GetPosition().y -= PHYSICS::GRAVITY * frametime;
    } else {
      player.foot.y = 0.0f;
    }

    u_view_pos.value = c_player.GetPosition();
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Processing(float frametime) {
  for (auto& s : p_floor) {
    CutOffVision(c_player.GetPosition(), c_player.GetFront(), s.pos, s.should_render);
  }

  entity_player.pos = c_player.GetPosition();

  ProcessingEnemies(frametime);
  ProcessingBullets(frametime);
  ProcessingPlayer(frametime);

  cannon_pos = glm::vec3(0.0f);

  cannon_pos = ((c_player.GetPosition() + c_player.GetFront() * 0.5f) + glm::normalize(glm::cross(c_player.GetFront(), c_player.GetUp())) * 0.25f) - c_player.GetUp() * 0.25f;

  if (viewing) {
    c_global.Update(GetAspectRatio());
    u_view.value = c_global.GetView();
    u_projection.value = c_global.GetProjection();
    u_view_pos.value = c_player.GetPosition();
  }

  u_model.value = glm::mat4(1.0f);
  u_flash.position.value = c_player.GetPosition();
  u_flash.direction.value = c_player.GetFront() + glm::vec3(0.0f, glm::abs((float)sin(glfwGetTime()) * 15.0f * frametime), 0.0f);

  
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

  // floor
  t_floor.Bind();
  t_floor.Activate();
  u_map.diffuse.value = u_map.specular.value = t_floor.Slot();
  u_map.shininess.value = 4.0f;
  Log::err(s_global.SetStructure(u_map));
  for (auto& member : p_floor) {
    if (member.should_render) {
      u_model.value = glm::translate(glm::mat4(1.0f), member.pos);
      Log::err(s_global.SetUniform(u_model));
      glDrawArrays(GL_TRIANGLES, 0, 36);
    }
  }


  // Rendering the objects
  t_wall.Bind();
  t_wall.Activate();
  u_map.diffuse.value = u_map.specular.value = t_wall.Slot();
  u_map.shininess.value = 4.0f;
  Log::err(s_global.SetStructure(u_map));
  for (auto& o : World) {
    if (o.should_render) {
      u_model.value = glm::translate(glm::mat4(1.0f), o.pos);
      u_model.value = glm::scale(u_model.value, o.size * 2.0f);
      Log::err(s_global.SetUniform(u_model));
      glDrawArrays(GL_TRIANGLES, 0, 36);
    }
  }
 
  // Rendering enemie
  t_enemie.Bind();
  t_enemie.Activate();
  u_map.diffuse.value = u_map.specular.value = t_enemie.Slot();
  u_map.shininess.value = 16.0f;
  Log::err(s_global.SetStructure(u_map));
  for (auto& e : enemies) {
    if (e.active && e.should_render) {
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
  u_model.value = glm::translate(glm::mat4(1.0f), c_player.GetPosition() + c_player.GetFront());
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
  for (auto& b : bullets) {
    if (b.active) {
      u_model.value = glm::translate(glm::mat4(1.0f), b.pos);
      u_model.value = glm::scale(u_model.value, glm::vec3(0.35f));
      Log::err(s_global.SetUniform(u_model));
      glDrawElements(GL_TRIANGLES, i_sphere.size(), GL_UNSIGNED_INT, &i_sphere[0]);
    }
  }
  a_sphere.Unbind();

  hud.Run();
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
}
