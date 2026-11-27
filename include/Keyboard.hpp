#pragma once

#include "BitAllocator.hpp"

class Keyboard {
private:
  BitAllocator<512> keys_;

public:
  Keyboard();
  ~Keyboard();
  Keyboard& operator=(const Keyboard&) = delete;
  Keyboard(const Keyboard&) = delete;

  bool GetKey(int key) noexcept;
  void SetKey(int key, bool state) noexcept;
};


