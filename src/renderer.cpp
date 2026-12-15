#include "../include/renderer.hpp"
#include "../include/raycaster.hpp"
#include "../include/terminal.hpp"
#include <algorithm>
#include <math.h>
#include <string>
#include <string_view>
#include <unistd.h>
#include <vector>

static constexpr std::string_view wallShades = " .:-=+*#%@";
static constexpr std::string_view wallBoundary = " .:-#";
// constexpr std::string_view wallShades =
// " .^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
// constexpr std::string_view floorShades = " .,-~";
static constexpr std::string_view floorShades = " ..:.,,--~=";

static float distance(float x1, float y1, float x2, float y2) {
  return std::hypot(x1 - x2, y1 - y2);
}

static bool isInViewCone(const Player &player, int mapX, int mapY) {
  float dx = static_cast<float>(mapX - player.x);
  float dy = static_cast<float>(mapY - player.y);
  float slope = atan2(dy, dx);
  float diff = std::remainder(slope - player.a, 2 * M_PI);
  return std::fabs(diff) <= player.FOV / 2;
}

static int calcBrightness(float dist, int grayMin, int grayMax) {
  int grayRange = grayMax - grayMin; // 24 grayscale shades: 232..255
  constexpr float attenuation = 0.15f;
  int level = static_cast<int>(grayRange / (1.0f + attenuation * dist));
  return std::clamp(grayMin + level, grayMin, grayMax);
}

static int calcShadow(int brightness, int nx, int ny) {
  float lightDirX = 0.8f; // Light coming from the right
  float lightDirY = 0.6f;
  float dotProduct = nx * lightDirX + ny * lightDirY;
  int shade = static_cast<int>((1 - dotProduct) * 6.0f);
  return std::clamp(brightness - shade, 232, 255);
}

static Cell renderMapCell(const Player &player, const Map &map, int mapX,
                          int mapY) {
  if (mapY < 0 || mapX < 0 || mapY >= map.height || mapX >= map.width) {
    return {' ', 232};
  }
  int playerX = static_cast<int>(player.x);
  int playerY = static_cast<int>(player.y);
  if (mapX == playerX && mapY == playerY) {
    return {'@', 255};
  }
  int idx = mapY * map.width + mapX;
  char tile = map.data[idx];
  int color;
  if (isInViewCone(player, mapX, mapY)) {
    float dist = distance(player.x, player.y, mapX, mapY);
    color = calcBrightness(dist, 245, 255);
  } else {
    color = (tile == '.') ? 240 : 245;
  }
  return {tile, color};
}

void calcMiniMap(Screen &screen, const Game &game) {
  const Player &player = game.player;
  const Map &map = game.map;

  int miniMapWidth = screen.width / 4 / 2;
  int miniMapHeight = screen.height / 4;

  int playerX = static_cast<int>(player.x);
  int playerY = static_cast<int>(player.y);

  int miniMapTop = playerY - miniMapHeight / 2;
  int miniMapBottom = playerY + miniMapHeight / 2;
  int miniMapLeft = playerX - miniMapWidth / 2;
  int miniMapRight = playerX + miniMapWidth / 2;

  int screenY = 0;

  for (int y = miniMapTop; y < miniMapBottom; y++) {
    int screenX = screen.width - miniMapWidth;
    for (int x = miniMapLeft; x < miniMapRight; x++) {
      screen.buffer[screenY * screen.width + screenX] =
          renderMapCell(player, map, x, y);
      screenX++;
    }
    screenY++;
  }
}

void calcFullMap(Screen &screen, const Game &game) {
  const Player &player = game.player;
  const Map &map = game.map;

  std::fill(screen.buffer.begin(), screen.buffer.end(), Cell{' ', 232});

  int mapPosX = (screen.width - map.width) / 2;
  int mapPosY = (screen.height - map.height) / 2;

  for (int mapY = 0; mapY < map.height; mapY++) {
    int screenY = mapPosY + mapY;
    if (screenY < 0 || screenY >= screen.height)
      continue;
    for (int mapX = 0; mapX < map.width; mapX++) {
      int screenX = mapPosX + mapX;
      if (screenX < 0 || screenX >= screen.width)
        continue;
      screen.buffer[screenY * screen.width + screenX] =
          renderMapCell(player, map, mapX, mapY);
    }
  }
}

void calculateScreen(Screen &screen, const Game &game) {
  if (game.showFullMap) {
    calcFullMap(screen, game);
    return;
  }
  const Player &player = game.player;
  const Map &map = game.map;
  std::vector<Cell> &buffer = screen.buffer;
  int N = screen.width; // No. of rays
  float halfH = screen.height / 2.0f;
  float maxDist = map.height - 2;
  for (int i = 0; i < N; i++) {
    float theta =
        player.a - player.FOV / 2.0f + i * (player.FOV / N); // angle of the ray
    auto [wallStart, wallEnd, dist, side, nx, ny] =
        DDA(theta, game.player, game.map, screen.height);
    int drawStart = std::max(0, wallStart);
    int drawEnd = std::min(screen.height - 1, wallEnd);
    for (int y = 0; y < screen.height; y++) {
      char c;
      int brightness = 0;

      if (y < drawStart) { // ceiling
        c = ' ';
      } else if (y == drawStart || y == drawEnd) { // wall boundary
        float wallNorm = std::clamp(dist / maxDist, 0.0f, 1.0f);
        int idx = static_cast<int>(
            std::round((1 - wallNorm) * (wallBoundary.size() - 1)));
        c = wallBoundary[idx];
        brightness = calcBrightness(dist, 244, 255);
        brightness = calcShadow(brightness, nx, ny);

      } else if (y <= drawEnd) { // wall
        float wallNorm = std::clamp(dist / maxDist, 0.0f, 1.0f);
        int idx = static_cast<int>(
            std::round(((1 - wallNorm) * (wallShades.size() - 1))));
        c = wallShades[idx];
        brightness = calcBrightness(dist, 244, 255);
        brightness = calcShadow(brightness, nx, ny);
      } else {
        float floorDist = halfH / (y - halfH);
        float floorNorm = std::clamp(floorDist / maxDist, 0.0f, 1.0f);
        int idx = static_cast<int>(
            std::round((1 - floorNorm) * (floorShades.size() - 1)));
        c = floorShades[idx];
        // brightness += static_cast<int>((1.0 - floorNorm) * 23);
        brightness = calcBrightness(floorDist, 232, 243);
      }

      buffer[y * screen.width + i].ascii = c;
      buffer[y * screen.width + i].color = brightness;
    }
  }
  calcMiniMap(screen, game);
}

void paintScreen(Screen &screen) {
  // build the output string from the buffer
  std::string &out = screen.output;
  std::vector<Cell> &buffer = screen.buffer;
  out.clear();
  out += console_codes::MOVE_CURSOR_HOME;

  int lastColor = -1;
  for (int y = 0; y < screen.height; y++) {
    for (int x = 0; x < screen.width; x++) {
      const Cell &cell = buffer[y * screen.width + x];
      if (cell.color != lastColor) {
        out += console_codes::GRAY;
        out += std::to_string(cell.color) + "m";
        lastColor = cell.color;
      }
      out += cell.ascii;
    }
    if (y < screen.height - 1)
      out += console_codes::MOVE_CURSOR_DOWN;
  }
  out += console_codes::RESET_COLOR;
  // one write per frame
  write(STDOUT_FILENO, out.data(), out.size());
}
