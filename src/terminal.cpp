#include "../include/terminal.hpp"
#include <sys/ioctl.h>
#include <unistd.h>

namespace terminal {
bool terminalSize(int &width, int &height) {
  struct winsize w;
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0) {
    width = w.ws_col;
    height = w.ws_row;
    return true;
  }
  return false;
}
void clearScreen() {
  write(STDOUT_FILENO, console_codes::CLEAR_SCREEN.data(),
        console_codes::CLEAR_SCREEN.size()); // clear once
  write(STDOUT_FILENO, console_codes::HIDE_CURSOR.data(),
        console_codes::HIDE_CURSOR.size()); // hide cursor
}

void hideCursor() {
  write(STDOUT_FILENO, console_codes::HIDE_CURSOR.data(),
        console_codes::HIDE_CURSOR.size()); // hide cursor
}

void showCursor() {
  write(STDOUT_FILENO, console_codes::SHOW_CURSOR.data(),
        console_codes::SHOW_CURSOR.size()); // show cursor
}

void moveCursorHome() {
  write(STDOUT_FILENO, console_codes::MOVE_CURSOR_HOME.data(),
        console_codes::MOVE_CURSOR_HOME.size());
}
} // namespace terminal
