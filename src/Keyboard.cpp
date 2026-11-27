#include "Keyboard.hpp"

Keyboard::Keyboard() {};
Keyboard::~Keyboard() {};

bool Keyboard::GetKey(int key) noexcept {
  return keys_.isTrue(key);
}

void Keyboard::SetKey(int key, bool state) noexcept{
  keys_.setBit(key, state);
}
