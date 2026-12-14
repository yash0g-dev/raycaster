#include "../include/game.hpp"
#include <cmath>

static bool isWalkable(const Map &map, float x, float y) {
  int gx = static_cast<int>(std::floor(x));
  int gy = static_cast<int>(std::floor(y));
  if (gx < 0 || gx >= map.width || gy < 0 || gy >= map.height) {
    return false;
  }
  return map.data[gy * map.width + gx] == '.';
}

void updatePlayerPosition(Player &player, const Map &map, char key) {
  switch (key) {
  case 'w': {
    float newX = player.x + std::cos(player.a) * player.moveSpeed;
    float newY = player.y + std::sin(player.a) * player.moveSpeed;
    if (isWalkable(map, newX, player.y)) {
      player.x = newX;
    }
    if (isWalkable(map, player.x, newY)) {
      player.y = newY;
    }
    break;
  }
  case 's': {
    float newX = player.x - std::cos(player.a) * player.moveSpeed;
    float newY = player.y - std::sin(player.a) * player.moveSpeed;
    if (isWalkable(map, newX, player.y)) {
      player.x = newX;
    }
    if (isWalkable(map, player.x, newY)) {
      player.y = newY;
    }
    break;
  }
  case 'a': {
    float newX = player.x + std::sin(player.a) * player.moveSpeed;
    float newY = player.y - std::cos(player.a) * player.moveSpeed;
    if (isWalkable(map, newX, player.y)) {
      player.x = newX;
    }
    if (isWalkable(map, player.x, newY)) {
      player.y = newY;
    }
    break;
  }
  case 'd': {
    float newX = player.x - std::sin(player.a) * player.moveSpeed;
    float newY = player.y + std::cos(player.a) * player.moveSpeed;
    if (isWalkable(map, newX, player.y)) {
      player.x = newX;
    }
    if (isWalkable(map, player.x, newY)) {
      player.y = newY;
    }
    break;
  }
  case 'j':
    player.a -= player.rotSpeed;
    break;
  case 'k':
    player.a += player.rotSpeed;
    break;
  }
}
