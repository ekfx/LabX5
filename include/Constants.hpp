#pragma once

// player
constexpr float JUMP_MARGIN = 0.1f;
constexpr float JUMP_INTERVAL = 0.25f;
constexpr float JUMP_INCREMENT = 1.0f;
constexpr float PLAYER_HEIGHT = 1.5f;
constexpr float PLAYER_ARM = 0.1f;
constexpr float PLAYER_FASTER = 4.0f;
constexpr float PLAYER_DEFAULT = 2.0f;
constexpr float PLAYER_WIDTH = 1.0f;
constexpr float PLAYER_MAX_LIFE = 1000.0f;
constexpr float PLAYER_ARMOR_DAMAGE_MULTIPLIER = 0.15f;

// Bullets
constexpr size_t MAX_BULLETS = 4096;
constexpr float BULLET_SPEED = 30.0f;
constexpr float BULLET_DAMAGE = 10.0f;
constexpr float FIRE_INTERVAL = 0.05f;
constexpr float RECHARGE_INTERVAL = 1.5f;
constexpr size_t MAGAZINE_SIZE = 240;
constexpr float BULLET_ANTIGRAVITY = 0.05f;

// global settings
constexpr long long WALL1 = -90;
constexpr long long WALL2 = 90;
constexpr float FLOOR_HEIGHT = 0.0f;
constexpr float CUBE_RADIUS = 0.5f;
constexpr float MAX_HEIGHT = 100.0f;
constexpr float GRAVITY = 9.18f;
constexpr size_t MAX_OBJECTS = 64;
constexpr float STAY_OUT_PADDING = 5.5f;
constexpr float POOR_CULLING = 0.25f;
constexpr float BACK_DRAW_DISTANCE = 5.0f;
constexpr float CAMERA_FOV = 90.0f;
constexpr float CAMERA_FOV_ZOOM = 30.0f;
constexpr float SPEED_MULTIPLIER = 0.9999f;

// Glboa Light settings
constexpr size_t U_POINTS_SIZE = 10;

// Enemies
constexpr size_t MAX_ENEMIES = 64;
constexpr float ENEMY_DISTANCE_ATTACK = 20.0f;
constexpr float ENEMY_FOV = 60.0f;
constexpr float ENEMY_SPEED = 1.5f;
// max values dont acts like constraints yet

