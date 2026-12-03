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
  GL::Image img("assets/concrete.jpg");
  if (img.log != ERR::SUCCESS) Log::err(img.log);

  t_floor.Generate(GL_TEXTURE_2D, GL_TEXTURE0, 0, img);
  if (t_floor.Log() != ERR::SUCCESS) Log::err(t_floor.Log());
  u_texture_slot.value = t_floor.Slot();
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::InitCardData() {
  glEnable(GL_MULTISAMPLE);
  glEnable(GL_DEPTH_TEST);
  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

  u_model.location = GL::MODEL;
  u_view.location = GL::VIEW;
  u_projection.location = GL::PROJECTION;
  u_texture_slot.location = GL::TEXTURE_SLOT;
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

  for (int i = WALL1; i < WALL2; i++) {
    for (int j = WALL1; j < WALL2; j++) {
      p_floor.push_back(glm::vec3(i, FLOOR_HEIGHT, j));
    }
  }

  Bullets.reserve(MAX_BULLETS);
  for (size_t i = 0; i < MAX_BULLETS; i++) {
    Bullets.push_back({});
  }
  
  wall.pos = glm::vec3(0.0f);
  wall.size = glm::vec3(10.0f);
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

    if (mouse.GetButton(GLFW_MOUSE_BUTTON_LEFT) && (glfwGetTime() - last_fired >= FIRE_INTERVAL)) {
      for (auto& b : Bullets) {
        if (b.active == false) {
          b.pos = c_player.GetPosition() - glm::vec3(0.0f, PLAYER_ARM, 0.0f);
          b.dir = c_player.GetFront();
          b.active = true;
          last_fired = glfwGetTime();
          break;
        }
      }

  int i = 0;
  int j = 0;
  for (auto& b : Bullets) {
    if (b.active) i++;
    j++;
  }
  std::cout << "Actives: " << i  << "/" << j << std::endl;
    }
  }
}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Processing(float frametime) {
  for (auto& b : Bullets) {
    if (b.active) {
      b.pos += b.dir * BULLET_SPEED * frametime;
      if (isEqualPadding(b, wall)) {
        std::cout << "Collide!\n";
      }
    }

    if (b.pos.x >= WALL1 * -1.0f || b.pos.x <= WALL1 ||
        b.pos.z <= WALL2 * -1.0f || b.pos.z >= WALL2 ||  
        b.pos.y >= 100.0f        || b.pos.y <= 0.0f    ) {
      b.active = false;
    }
  }

  if (playing) {
    // updates all matrices
    c_player.Update(GetAspectRatio());
    u_view.value = c_player.GetView();
    u_projection.value = c_player.GetProjection();

    // calculates head's and foot's player
    player.head = c_player.GetPosition();
    player.foot = c_player.GetPosition();
    player.foot.y -= PLAYER_HEIGHT;

    // adds jump to position and gravity to jump power
    c_player.GetPosition().y += jump_power * frametime;
    if (jump_power > 0.0f) jump_power -= GRAVITY * frametime;

    // adds gravity to player
    if (player.foot.y >= FLOOR_HEIGHT) {
      c_player.GetPosition().y -= GRAVITY * frametime;
    }

    //std::cout << "HEAD:" << player.head.x << "x" << player.head.y << "x" << player.head.z << "_FOOT:" << player.foot.x << "x" << player.foot.y << "x" << player.foot.z << "_JUMP_POWER:" << jump_power << "\r";
  }

  if (viewing) {
    c_global.Update(GetAspectRatio());
    u_view.value = c_global.GetView();
    u_projection.value = c_global.GetProjection();
  }

  u_model.value = glm::mat4(1.0f);

}

///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////

void LabX5::Rendering() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  s_global.Use();
  a_cube.Bind();
  t_floor.Bind();
  t_floor.Activate();
  Log::err(s_global.SetUniform(u_view));
  Log::err(s_global.SetUniform(u_projection));
  Log::err(s_global.SetUniform(u_texture_slot));
  for (auto& member : p_floor) {
    u_model.value = glm::translate(glm::mat4(1.0f), member);
    Log::err(s_global.SetUniform(u_model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }

  u_model.value = glm::translate(glm::mat4(1.0f), wall.pos);
  u_model.value = glm::scale(u_model.value, wall.size);
  Log::err(s_global.SetUniform(u_model));
  glDrawArrays(GL_TRIANGLES, 0, 36);


  t_floor.Unbind();
  for (auto& b : Bullets) {
    u_model.value = glm::translate(glm::mat4(1.0f), b.pos);
    u_model.value = glm::scale(u_model.value, glm::vec3(0.25f));
    Log::err(s_global.SetUniform(u_model));
    glDrawArrays(GL_TRIANGLES, 0, 36);
  }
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
}
