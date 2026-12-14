#pragma once
#include <string>

struct Player {
  float x;
  float y;
  float a; // angle 0deg is the starting direction of the player (facing right)
  float moveSpeed;
  float rotSpeed;
  Player() : x(2.5f), y(2.4f), a(0.0f), moveSpeed(0.1f), rotSpeed(0.1f) {}
};

struct Map {
  int width;
  int height;
  std::string data;
  Map() : width(16), height(16) {
    data += "################";
    data += "#..............#";
    data += "#.......########";
    data += "#..............#";
    data += "#......##......#";
    data += "#......##......#";
    data += "#..............#";
    data += "###............#";
    data += "##.............#";
    data += "#......####..###";
    data += "#......#.......#";
    data += "#......#.......#";
    data += "#..............#";
    data += "#......#########";
    data += "#..............#";
    data += "################";
  }
};

struct Game {
  Player player;
  Map map;
  bool running = true;
};

void updatePlayerPosition(Player &player, const Map &map, char key);
