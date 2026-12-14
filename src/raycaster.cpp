#include "../include/raycaster.hpp"
#include <algorithm>
#include <cmath>
// DDA : Digital Differntial Analysis
WallSlice DDA(float theta, const Player &player, const Map &map,
              int nScreenHeight) {
  constexpr float MIN_WALL_DIST = 1e-3f;
  constexpr float MAX_RAY_DIST = 1e30f; // extremely large value
  constexpr float EPS = 1e-6f;          // epsilon  avoids going to infinity

  float rayDirX = std::cos(theta);
  float rayDirY = std::sin(theta);
  float deltaDistX =
      std::abs(rayDirX) < EPS ? MAX_RAY_DIST : std::abs(1 / rayDirX);
  float deltaDistY =
      std::abs(rayDirY) < EPS ? MAX_RAY_DIST : std::abs(1 / rayDirY);

  // current grid cell of the player
  int mapX = static_cast<int>(player.x);
  int mapY = static_cast<int>(player.y);

  float sideDistX; // distance from the player to the first grid boundary
  float sideDistY;
  int stepX;    // Which direction the ray travels along x ; 1 right , -1 left
  int stepY;    // Which direction the ray travels along y ; 1 up , -1 down
  int side = 0; // which axis boundary was crossed last ; 0 : x , 1 : y
  float prepWallDist; // perpendicular distance to the wall (avoids fisheye view
                      //   caused by euclidean)
  float wallHeight;

  stepX = (rayDirX < 0) ? -1 : 1;
  sideDistX = (rayDirX < 0) ? (player.x - mapX) * deltaDistX
                            : (mapX + 1 - player.x) * deltaDistX;
  stepY = (rayDirY < 0) ? -1 : 1;
  sideDistY = (rayDirY < 0) ? (player.y - mapY) * deltaDistY
                            : (mapY + 1 - player.y) * deltaDistY;
  bool hit = false;
  while (mapX >= 0 && mapX < map.width && mapY >= 0 && mapY < map.height) {
    if (map.data[mapY * map.width + mapX] == '#') {
      hit = true;
      break;
    }
    if (sideDistX < sideDistY) { // pick the cell whichever is closer
      sideDistX += deltaDistX;
      mapX += stepX;
      side = 0;
    } else {
      sideDistY += deltaDistY;
      mapY += stepY;
      side = 1;
    }
  }
  int nx = (side == 0) ? -stepX : 0.0f;
  int ny = (side == 1) ? -stepY : 0.0f;
  if (!hit) {
    int mid = nScreenHeight / 2;
    return {mid, mid - 1, MAX_RAY_DIST, side, nx, ny};
  }

  float safeDirX =
      (std::abs(rayDirX) < EPS) ? (rayDirX < 0 ? -EPS : EPS) : rayDirX;
  float safeDirY =
      (std::abs(rayDirY) < EPS) ? (rayDirY < 0 ? -EPS : EPS) : rayDirY;

  if (side == 0) {
    // NOTE : d * rayDirX(cost(theta)) = x-projection(shadow along x axis)
    // => d = x-projection / rayDirX(cos(theta))
    prepWallDist = (mapX - player.x + (1 - stepX) / 2) / safeDirX;
  } else {
    prepWallDist = (mapY - player.y + (1 - stepY) / 2) / safeDirY;
  }
  prepWallDist =
      prepWallDist * std::cos(theta - player.a); // remove fisheye effect
  prepWallDist = std::max(prepWallDist, MIN_WALL_DIST);
  // NOTE:  wall height is inversely proportional to d
  wallHeight = nScreenHeight / prepWallDist;
  int wallStart = nScreenHeight / 2 + -wallHeight / 2;
  int wallEnd = nScreenHeight / 2 + wallHeight / 2;
  return {wallStart, wallEnd, prepWallDist, side, nx, ny};
}
