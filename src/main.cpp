#include "../include/game.hpp"
#include "../include/input.hpp"
#include "../include/renderer.hpp"
#include "../include/terminal.hpp"
#include <unistd.h> // for usleep()

void handleResize(Screen &screen) {
  int width, height;
  if (terminal::pollResize(width, height)) {
    screen.resize(width, height);
  }
}

void handleUserInput(Game &game) {
  char key;
  if (input::pollKey(key, 0)) {
    if (key == 'q') {
      game.running = false;
    } else if (key == 'm' || key == 'M') {
      game.showFullMap = !game.showFullMap;
    } else {
      updatePlayerPosition(game.player, game.map, key);
    }
  }
}

void gameLoop(Game &game, Screen &screen) {
  while (game.running) {
    handleUserInput(game);
    handleResize(screen);
    calculateScreen(screen, game);
    paintScreen(screen);
    usleep(10000);
  }
}

int main() {
  Game game;
  Screen screen;
  int width, height;
  if (!terminal::terminalSize(width, height)) {
    width = 80;
    height = 24;
  }

  terminal::init();
  screen.resize(width, height);

  input::init();

  gameLoop(game, screen);

  input::cleanup();
  terminal::showCursor();

  return 0;
}
