#pragma once

#include <chrono>

class Clock
{
private:
  bool firstTime = true;
  std::chrono::duration<double> DELTA;
  std::chrono::steady_clock::time_point TICK;
  std::chrono::steady_clock::time_point A;
  std::chrono::steady_clock::time_point B;

public:
  void Run() noexcept;
  double Frametime() noexcept;
  float FPS() noexcept;
  bool Tick(const float &s) noexcept;
};
