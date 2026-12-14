#include "../include/renderer.hpp"
#include "../include/raycaster.hpp"
#include "../include/terminal.hpp"
#include <algorithm>
#include <string>
#include <string_view>
#include <unistd.h> // for write()
#include <vector>

constexpr std::string_view wallShades = " .:-=+*#%@";
constexpr std::string_view wallBoundary = " .:-#";
// constexpr std::string_view wallShades =
// " .^\",:;Il!i><~+_-?][}{1)(|\\/tfjrxnuvczXYUJCLQ0OZmwqpdbkhao*#MW&8%B@$";
// constexpr std::string_view floorShades = " .,-~";
constexpr std::string_view floorShades = " ..:.,,--~=";

int calcBrightness(float dist, int grayMin, int grayMax) {
  int grayRange = grayMax - grayMin; // 24 grayscale shades: 232..255
  constexpr float attenuation = 0.15f;
  int level = static_cast<int>(grayRange / (1.0f + attenuation * dist));
  return std::clamp(grayMin + level, grayMin, grayMax);
}

int calcShadow(int brightness, int nx, int ny) {
  float lightDirX = 0.8f; // Light coming from the right
  float lightDirY = 0.6f;
  float dotProduct = nx * lightDirX + ny * lightDirY;
  int shade = static_cast<int>((1 - dotProduct) * 6.0f);
  return std::clamp(brightness - shade, 232, 255);
}

void calculateScreen(Screen &screen, const Game &game) {
  const Player &player = game.player;
  const Map &map = game.map;
  std::vector<Cell> &buffer = screen.buffer;
  int N = screen.width; // No. of rays
  float halfH = screen.height / 2.0f;
  float maxDist = map.height - 2;
  for (int i = 0; i < N; i++) {
    float theta =
        player.a - screen.FOV / 2.0f + i * (screen.FOV / N); // angle of the ray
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
