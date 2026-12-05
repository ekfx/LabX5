#include "LabX5.hpp"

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
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////


void LabX5::InitTextures() {
  // Warning:
  // I know there's a better way to do it voiding to creating multiple
  // textures and without the limit of 16 slots, but this is because I
  // don't know yet how to use UV to move the offset and use multiple
  // textures in one image.

  {
    GL::Image img("assets/sky.jpg");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    t_floor.Generate(GL_TEXTURE_2D, GL_TEXTURE0, 0, img);
    if (t_floor.Log() != ERR::SUCCESS) Log::err(t_floor.Log());
    u_texture_slot.value = t_floor.Slot();
  }

  {
    GL::Image img("assets/concrete.jpg");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    t_wall.Generate(GL_TEXTURE_2D, GL_TEXTURE1, 0, img);
    if (t_wall.Log() != ERR::SUCCESS) Log::err(t_wall.Log());
    u_texture_slot.value = t_wall.Slot();
  }

  {
    GL::Image img("assets/concrete-black.jpg");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    t_bullet.Generate(GL_TEXTURE_2D, GL_TEXTURE2, 0, img);
    if (t_bullet.Log() != ERR::SUCCESS) Log::err(t_bullet.Log());
    u_texture_slot.value = t_bullet.Slot();
  }

  {
    GL::Image img("assets/bullet.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    t_enemie.Generate(GL_TEXTURE_2D, GL_TEXTURE3, 0, img);
    if (t_enemie.Log() != ERR::SUCCESS) Log::err(t_enemie.Log());
    u_texture_slot.value = t_enemie.Slot();
  }

  {
    GL::Image img("assets/enemie.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    t_light.Generate(GL_TEXTURE_2D, GL_TEXTURE4, 0, img);
    if (t_light.Log() != ERR::SUCCESS) Log::err(t_light.Log());
    u_texture_slot.value = t_light.Slot();
  }

  {
    GL::Image img("assets/light.png");
    if (img.log != ERR::SUCCESS) Log::err(img.log);

    t_sky.Generate(GL_TEXTURE_2D, GL_TEXTURE5, 0, img);
    if (t_sky.Log() != ERR::SUCCESS) Log::err(t_sky.Log());
    u_texture_slot.value = t_sky.Slot();
  }

}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitCardData() {
  glEnable(GL_MULTISAMPLE);
  glEnable(GL_DEPTH_TEST);
  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

  ///////////////////////////////////////////////////
  /// Creation

  u_model.location = GL::MODEL;
  u_view.location = GL::VIEW;
  u_projection.location = GL::PROJECTION;
  u_texture_slot.location = GL::TEXTURE_SLOT;
  u_view_pos.location = GL::VIEWER_POSITION;

  for (size_t i = 0; i < U_POINTS_SIZE; i++) {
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
  std::uniform_real_distribution<float> r(WALL1, WALL2);

  for (size_t i = 0; i < U_POINTS_SIZE; i++) {
    u_points[i].position.value = glm::vec3(r(mt), 15.0f, r(mt));
    u_points[i].ambient.value = glm::vec3(0.1f);
    u_points[i].diffuse.value = glm::vec3(0.2f);
    u_points[i].specular.value = glm::vec3(0.2f);
    u_points[i].constant.value = 1.0f;
    u_points[i].linear.value = 0.017f;
    u_points[i].quadratic.value = 0.014f;
  }

  u_flash.position.value = c_player.GetPosition();
  u_flash.direction.value = c_player.GetFront();
  u_flash.ambient.value = glm::vec3(0.1f);
  u_flash.diffuse.value = glm::vec3(1.0f);
  u_flash.specular.value = glm::vec3(1.0f);
  u_flash.constant.value = 1.0f;
  u_flash.linear.value = 0.0017f;
  u_flash.quadratic.value = 0.00014f; 
  u_flash.cutOff.value = cos(glm::radians(12.5f));
  u_flash.cutOff.value = cos(glm::radians(12.0f));

  u_sun.direction.value = glm::vec3(0.0f, -1.0f, 0.0f);
  u_sun.ambient.value = glm::vec3(0.1f);
  u_sun.diffuse.value = glm::vec3(1.0f);
  u_sun.specular.value = glm::vec3(1.0f);
  u_sun.cutOff.value = cos(359.0f);
  u_sun.cutOff.value = cos(359.0f);
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitData() {
  while (c_player.GetPosition().y < PLAYER_HEIGHT) {
    c_player.InMove(UP, 0.01f);
  }
  c_player.Set(SPEED, player_speed);
  player.head = c_player.GetPosition();
  player.foot = c_player.GetPosition() - glm::vec3(0.0f, player.head.y - PLAYER_HEIGHT, 0.0f);
  entity_player.size = glm::vec3(PLAYER_WIDTH / 2);

  for (int i = WALL1; i < WALL2; i++) {
    for (int j = WALL1; j < WALL2; j++) {
      p_floor.push_back({glm::vec3(i, FLOOR_HEIGHT, j)});
    }
  }

  Bullets.reserve(MAX_BULLETS);
  for (size_t i = 0; i < MAX_BULLETS; i++) {
    Bullets.push_back({});
  }
  
  World.reserve(MAX_OBJECTS);
  World.push_back({glm::vec3(10.0f, 5.0f, 0.0f), glm::vec3(0.5f, 5.0f, 10.0f)});
  World.push_back({glm::vec3(5.0f, 10.0f, 0.0f), glm::vec3(5.0f, 0.5f, 10.0f)});
  World.push_back({glm::vec3(-10.0f, 5.0f, 0.0f), glm::vec3(0.5f, 5.0f, 10.0f)});
  World.push_back({glm::vec3(0.0f, 5.0f, 10.0f), glm::vec3(10.0f, 5.0f, 0.5f)});

  std::random_device rd{};
  std::mt19937 mt{rd()};
  std::uniform_real_distribution<float> r(WALL1, WALL2);
  Enemies.reserve(MAX_ENEMIES);
  for (size_t i = 0; i < MAX_ENEMIES; i++) {
    Enemies.push_back({glm::vec3(r(mt), 1.0f, r(mt)), glm::vec3(0.25f, 1.0f,0.25f), glm::vec3(sin(r(mt)), 0.0f, cos(r(mt))), true});
  }

  GameData.resize(NUMBER_OF_TOTAL);
  int last_index = 0;
  for (int i = 0; i < NUMBER_OF_TOTAL; i++) {
    if (i < NUMBER_OF_ENEMIES) {
      GameData.position[i] = glm::vec3(r(mt), 1.0f, r(mt));
      GameData.direction[i] = glm::vec3(0.25f, 1.0f, 0.25f);
      GameData.size[i] = glm::vec3(sin(r(mt)), 0.0f, cos(r(mt)));
      GameData.life[i] = ENEMY_LIFE_MAX;
      GameData.speed[i] = ENEMY_SPEED;
      GameData.type[i] = ENEMY;
      GameData.should_render[i] = true;
      GameData.active[i] = true;
      last_index = i;
    }
    else if (i < last_index + NUMBER_OF_OBJECTS) {
      GameData.position[i] = glm::vec3(0.0f);
      GameData.direction[i] = glm::vec3(0.0f);
      GameData.size[i] = glm::vec3(0.0f);
      GameData.life[i] = 0.0f;
      GameData.speed[i] = 0.0f;
      GameData.type[i] = OBJECT;
      GameData.should_render[i] = true;
      GameData.active[i] = false;
      last_index = i;
    } 
    else if (i < last_index + NUMBER_OF_BULLETS) {
      GameData.position[i] = glm::vec3(0.0f);
      GameData.direction[i] = glm::vec3(0.0f);
      GameData.size[i] = glm::vec3(0.025f);
      GameData.life[i] = 0.0f;
      GameData.speed[i] = 0.0f;
      GameData.type[i] = BULLET;
      GameData.should_render[i] = true;
      GameData.active[i] = false;
      last_index = i;
    }
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Initialize() {
  glfwSetInputMode(GetWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
  glfwSwapInterval(0);
  InitShaders();
  InitBuffers();
  InitTextures();
  InitCardData();
  InitData();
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
    c_global.InCursor(mouse.GetPositionX(), mouse.GetPositionY()); 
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
      c_player.GetPosition() += (c_player.GetFront() * glm::vec3(1.0f, 0.0f, 1.0f)) * player_speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_A)){
      c_player.GetPosition() -= glm::normalize(glm::cross(c_player.GetFront(), c_player.GetUp())) * player_speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_S)){
      c_player.GetPosition() -= (c_player.GetFront() * glm::vec3(1.0f, 0.0f, 1.0f)) * player_speed * frametime;
    } 
    if (keyboard.GetKey(GLFW_KEY_D)){
      c_player.GetPosition() += glm::normalize(glm::cross(c_player.GetFront(), c_player.GetUp())) * player_speed * frametime;
    }
    if (keyboard.GetKey(GLFW_KEY_R)){
      last_recharged = glfwGetTime();
    }

    if (keyboard.GetKey(GLFW_KEY_LEFT_SHIFT)) {
      c_player.InCursor(mouse.GetPositionX() + cos(sin(glfwGetTime() * 20.0f)) * 5.0f, mouse.GetPositionY() + cos(glfwGetTime() * 20.0f) * 5.0f);
      player_speed = PLAYER_FASTER;
    } else {
      player_speed = PLAYER_DEFAULT;
    }
    
    if (keyboard.GetKey(GLFW_KEY_SPACE)) {
      if (c_player.GetPosition().y - PLAYER_HEIGHT <= JUMP_MARGIN && (glfwGetTime() - last_jump >= JUMP_INTERVAL)) {
        jump_power += JUMP_INCREMENT;
        last_jump = glfwGetTime();
      }
    }

    if (mouse.GetButton(GLFW_MOUSE_BUTTON_LEFT) && (glfwGetTime() - last_fired >= FIRE_INTERVAL) && (glfwGetTime() - last_recharged >= RECHARGE_INTERVAL)) {
      for (int i = 0; i < NUMBER_OF_TOTAL; i++) {
        if (GameData.type[i] == BULLET) {
          if (GameData.active[i] == false) {
            GameData.position[i] = c_player.GetPosition() - glm::vec3(0.0f, PLAYER_ARM, 0.0f);
            GameData.direction[i] = c_player.GetFront();
            GameData.active[i] = true;
            last_fired = glfwGetTime();
            fired_bullets++;
            break;
          }
        }
      }

      int j = 0;
      for (int i = 0; i < Bullets.size(); i++) {
        if (Bullets[i].active) j++;
      }
      std::cout << "ACTIVE: " << j << "/" << Bullets.size() << std::endl;
    }
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Processing(float frametime) {
  std::cout << "POSITION: " << c_player.GetPosition().x << "x" << c_player.GetPosition().y << "x" << c_player.GetPosition().z << " - DIRECTION: " << c_player.GetFront().x << "x" << c_player.GetFront().y << "x" << c_player.GetFront().z << " - Bullets Size: " << (Bullets.size() * sizeof(Bullet)) / 1024 << " - World Size: " << (World.size() * sizeof(obj3d)) / 1024 << " - Enemies: " << (Enemies.size() * sizeof(entity3d)) / 1024 << " -  p_floor size: " << (p_floor.size() * sizeof(spot3d)) / 1024 << std::endl;

  // update position and frustum
  for (int i = 0; i < NUMBER_OF_TOTAL; i++) {
    if(GameData.active[i]) {
      if (glm::dot(glm::normalize(c_player.GetFront()), glm::normalize(GameData.position[i] - c_player.GetPosition())) <= POOR_CULLING) {
        GameData.should_render[i] = false;
      } else {
        GameData.should_render[i] = true;
      }

      GameData.position[i] += GameData.direction[i] * GameData.speed[i] * frametime;
    }
  }

  // Collision
  for (int i = 0; i < NUMBER_OF_TOTAL; i++) {
    if (GameData.active[i]) {
      for (int j = 0; j < NUMBER_OF_TOTAL; j++) {
        if (GameData.active[i] && j != i) {
          if (isEqualPadding(GameData.position[i], GameData.direction[i], GameData.position[i], GameData.direction[i])) {
            if (GameData.type[i] == ENEMY && GameData.type[j] == BULLET) {
              GameData.life[i] -= BULLET_DAMAGE;
            } 
            else if (GameData.type[i] == BULLET && GameData.type[j] == OBJECT) {
              GameData.active[i] = false;
            }
            else if (GameData.type[i] == ENEMY && GameData.type[j] == OBJECT) {
              GameData.direction[i] *= 1.0f;
            }
          }
        }
      }
    }
  }

  // Life
  for (int i = 0; i < NUMBER_OF_TOTAL; i++) {
    if (GameData.type[i] == ENEMY && GameData.life[i] <= 0.0f) {
      GameData.active[i] = false;
    }
  }

  if (playing) {
    entity_player.pos = c_player.GetPosition();
    for (int i = 0; i < NUMBER_OF_TOTAL; i++) {
      if (isEqualPadding(entity_player.pos, entity_player.size, GameData.position[i], GameData.direction[i])) {
        if (c_player.GetFront().x <= 0.0f) {
          c_player.GetPosition() += glm::vec3(STAY_OUT_PADDING) * frametime;
        } else {
          c_player.GetPosition() += glm::vec3(-STAY_OUT_PADDING, STAY_OUT_PADDING, STAY_OUT_PADDING) * frametime;
        }
      }
    }

    // updates all matrices
    c_player.Update(GetAspectRatio());
    u_view.value = c_player.GetView();
    u_projection.value = c_player.GetProjection();

    // calculates head's and foot's player
    player.head = c_player.GetPosition();
    player.foot = c_player.GetPosition();
    player.foot.y -= PLAYER_HEIGHT;

    // adds jump to position and gravity to jump power
    if (jump_power > 0.0f) {
      jump_power -= GRAVITY * frametime;
      c_player.GetPosition().y += jump_power * frametime;
    }

    // adds gravity to player
    if (player.foot.y >= FLOOR_HEIGHT) {
      c_player.GetPosition().y -= GRAVITY * frametime;
    } else {
      player.foot.y = 0.0f;
    }

    u_view_pos.value = c_player.GetPosition();
  }

  if (viewing) {
    c_global.Update(GetAspectRatio());
    u_view.value = c_global.GetView();
    u_projection.value = c_global.GetProjection();
    u_view_pos.value = c_player.GetPosition();
  }

  u_model.value = glm::mat4(1.0f);
  u_flash.position.value = c_player.GetPosition();
  u_flash.direction.value = c_player.GetFront();


/*

  /////////////////////////////////////
  /// Bullets Processing
  for (auto& b : Bullets) {
    if (b.active) {
      // makes the bullet flies and check collision
      b.pos += b.dir * BULLET_SPEED * frametime;
      for (auto& o : World) {
        if (isEqualPadding(b,o)) {
          b.active = false;
        }
      }
    }

    // makes the bullet inactive if go out the bounds
    if (b.pos.x >= WALL1 * -1.0f || b.pos.x <= WALL1 ||
        b.pos.z <= WALL2 * -1.0f || b.pos.z >= WALL2 ||  
        b.pos.y >= 100.0f        || b.pos.y <= 0.0f    ) {
      b.active = false;
    }
  }

  if (fired_bullets >= MAGAZINE_SIZE) {
    fired_bullets = 0;
    size_t a = 0;
    last_recharged = a-1;
  }

  for (auto& s : p_floor) {
    if (glm::dot(glm::normalize(c_player.GetFront()), glm::normalize(s.pos - c_player.GetPosition())) <= POOR_CULLING) {
       s.should_render = false;
    } else {
       s.should_render = true;
    }
  }

  //////////////////////////////////
  /// Enemies Processing
  for (auto& e : Enemies) {
    if (e.active) {

      // makes walk and collision
      e.pos += e.dir * player_speed * frametime;
      for (auto& o : World) {
        if (isEqualPadding(e,o)) {
          e.dir *= -1.0f;
        }

        //// Poor culling
        if (glm::dot(glm::normalize(c_player.GetFront()), glm::normalize(e.pos - c_player.GetPosition())) <= POOR_CULLING) {
          e.should_render = false;
        } else {
          e.should_render = true;
        }

        //// Poor culling
        if (glm::dot(glm::normalize(c_player.GetFront()), glm::normalize(o.pos - c_player.GetPosition())) <= POOR_CULLING) {
          o.should_render = false;
        } else {
          o.should_render = true;
        }
      }

      // inverse direction if collides
      if (e.pos.x >= WALL1 * -1.0f || e.pos.x <= WALL1 ||
        e.pos.z <= WALL2 * -1.0f || e.pos.z >= WALL2 ||  
        e.pos.y >= 100.0f        || e.pos.y <= 0.0f) {
          e.dir *= -1.0f;
      }

      // down up life if got fired
      for (auto& b : Bullets) {
        if (isEqualPadding(e,b)) {
          e.life -= BULLET_DAMAGE;
        }
      }

      // deactives if lifes equal zero
      if (e.life <= 0.0f) {
        e.active = false;
      }
    }
    
  }

  ///////////////////////////////////////
  /// Checks player 
  if (playing) {
    entity_player.pos = c_player.GetPosition();
    for (auto& o : World) {
      if (isEqualPadding(entity_player,o)) {
        //c_player.GetPosition() -= (glm::abs(c_player.GetFront()) - c_player.GetRight()) * 1.8f * frametime;

        if (c_player.GetFront().x <= 0.0f) {
          c_player.GetPosition() += glm::vec3(STAY_OUT_PADDING) * frametime;
        } else {
          c_player.GetPosition() += glm::vec3(-STAY_OUT_PADDING, STAY_OUT_PADDING, STAY_OUT_PADDING) * frametime;
        }
      }
    }

    // updates all matrices
    c_player.Update(GetAspectRatio());
    u_view.value = c_player.GetView();
    u_projection.value = c_player.GetProjection();

    // calculates head's and foot's player
    player.head = c_player.GetPosition();
    player.foot = c_player.GetPosition();
    player.foot.y -= PLAYER_HEIGHT;

    // adds jump to position and gravity to jump power
    if (jump_power > 0.0f) {
      jump_power -= GRAVITY * frametime;
      c_player.GetPosition().y += jump_power * frametime;
    }

    // adds gravity to player
    if (player.foot.y >= FLOOR_HEIGHT) {
      c_player.GetPosition().y -= GRAVITY * frametime;
    } else {
      player.foot.y = 0.0f;
    }

    u_view_pos.value = c_player.GetPosition();
  }

  if (viewing) {
    c_global.Update(GetAspectRatio());
    u_view.value = c_global.GetView();
    u_projection.value = c_global.GetProjection();
    u_view_pos.value = c_player.GetPosition();
  }

  u_model.value = glm::mat4(1.0f);
  u_flash.position.value = c_player.GetPosition();
  u_flash.direction.value = c_player.GetFront();
*/
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Rendering() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  // Rendering the floor
  s_global.Use();
  for (int i = 0; i < U_POINTS_SIZE; i++) Log::err(s_global.SetStructure(u_points[i]));
  Log::err(s_global.SetStructure(u_flash));
  Log::err(s_global.SetStructure(u_sun));
  Log::err(s_global.SetUniform(u_view_pos));
  Log::err(s_global.SetStructure(u_map));
  a_cube.Bind();

  // Rendering sky
  t_sky.Bind();
  t_sky.Activate();
  u_map.diffuse.value = u_map.specular.value = t_sky.Slot();
  u_map.shininess.value = 1.0f;
  Log::err(s_global.SetStructure(u_map));
  Log::err(s_global.SetUniform(u_view));
  Log::err(s_global.SetUniform(u_projection)); 
  u_model.value = glm::scale(glm::mat4(1.0f), glm::vec3(150.0f));
  Log::err(s_global.SetUniform(u_model));
  glDrawArrays(GL_TRIANGLES, 0, 36);

  t_floor.Bind();
  t_floor.Activate();
  u_map.diffuse.value = u_map.specular.value = t_floor.Slot();
  u_map.shininess.value = 4.0f;
  Log::err(s_global.SetStructure(u_map));
  for (int i = 0; i < NUMBER_OF_TOTAL; i++) {
    if (GameData.should_render[i]) {
      u_model.value = glm::translate(glm::mat4(1.0f), GameData.position[i]);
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

  // rendering bullets
  t_bullet.Bind();
  t_bullet.Activate();
  u_map.diffuse.value = u_map.specular.value = t_bullet.Slot();
  u_map.shininess.value = 64.0f;
  Log::err(s_global.SetStructure(u_map));
  for (auto& b : Bullets) {
    if (b.active) {
      u_model.value = glm::translate(glm::mat4(1.0f), b.pos);
      u_model.value = glm::scale(u_model.value, glm::vec3(0.05f));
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
  for (auto& e : Enemies) {
    if (e.active && e.should_render) {
      u_model.value = glm::translate(glm::mat4(1.0f), e.pos);
      u_model.value = glm::scale(u_model.value, e.size * 2.0f);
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
  u_map.shininess.value = 1.0f;
  Log::err(s_global.SetStructure(u_map));
  for (int i = 0; i < U_POINTS_SIZE; i++) {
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
  t_sky.Destroy();
}
