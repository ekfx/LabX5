#pragma once

#include "BitAllocator.hpp"

class Mouse {
private:
  BitAllocator<64> buttons_;
  float x_, y_;

public:
  Mouse();
  ~Mouse();
  Mouse& operator=(const Mouse&) = delete;
  Mouse(const Mouse&) = delete;

  bool GetButton(int button) noexcept;
  void SetButton(int button, bool state) noexcept;

  float GetPositionX() noexcept;
  float GetPositionY() noexcept;
  void SetPosition(float x, float y) noexcept;
};

