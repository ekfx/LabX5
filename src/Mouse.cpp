#include "Mouse.hpp"

Mouse::Mouse() {
  x_ = y_ = 0.0f;
}

Mouse::~Mouse() {

}

bool Mouse::GetButton(int button) noexcept {
  return buttons_.isTrue(button);
}

void Mouse::SetButton(int button, bool state) noexcept {
  buttons_.setBit(button, state);
}

float Mouse::GetPositionX() noexcept {
  return x_;
}

float Mouse::GetPositionY() noexcept{
  return y_;
}

void Mouse::SetPosition(float x, float y) noexcept {
  x_ = x;
  y_ = y;
}
