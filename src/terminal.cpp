#include "../include/terminal.hpp"
#include <csignal>
#include <cstdio>
#include <signal.h>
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

static volatile sig_atomic_t resize_flag = 0;

static void toggleResize(int) { resize_flag = 1; }

bool pollResize(int &width, int &height) {
  if (resize_flag) {
    resize_flag = 0;
    clearScreen();
    return terminalSize(width, height);
  }
  return false;
}

void clearScreen() {
  write(STDOUT_FILENO, console_codes::CLEAR_SCREEN.data(),
        console_codes::CLEAR_SCREEN.size()); // clear once
  write(STDOUT_FILENO, console_codes::HIDE_CURSOR.data(),
        console_codes::HIDE_CURSOR.size()); // hide cursor
}

void init() {
  struct sigaction sa = {0};
  sa.sa_handler = toggleResize;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = SA_RESTART;
  if (sigaction(SIGWINCH, &sa, NULL) == -1)
    perror("sigaction");
  clearScreen();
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
