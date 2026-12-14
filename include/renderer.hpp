#pragma once

#include "../include/game.hpp"
#include <cmath>
#include <string>
#include <vector>

struct Cell {
  char ascii;
  int color;
};

struct Screen {
  int width;
  int height;
  int size;
  float FOV = 75.0f * (M_PI / 180.0f); // field of view
  std::vector<Cell> buffer;
  std::string output;
  Screen() : width(80), height(24), size(width * height), buffer(size) {}
  void resize(int newWidth, int newHeight) {
    width = newWidth;
    height = newHeight;
    size = width * height;
    buffer.resize(size);
  }
};

void calculateScreen(Screen &screen, const Game &game);

void paintScreen(Screen &screen);
