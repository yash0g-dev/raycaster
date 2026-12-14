#pragma once
#include "../include/game.hpp"

struct WallSlice {
  int start;
  int end;
  float dist;
  int side; // 0 for x-side, 1 for y-side
  int nx;   // normal x-component of the wall
  int ny;   // normal y-component of the wall
};

WallSlice DDA(float theta, const Player &player, const Map &map,
              int nScreenHeight);
