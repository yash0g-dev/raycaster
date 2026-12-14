#include "../include/input.hpp"
#include <cstdlib>
#include <fcntl.h>
#include <poll.h>
#include <sys/types.h>
#include <termios.h>
#include <unistd.h>

namespace input {
struct termios original_termios;
int original_flags;

// Hide cursor and disable echoing of input characters.
//  by updating terminal attributes
//  Set terminal to non-blocking mode.
void init() {
  struct termios termios_p;
  tcgetattr(STDIN_FILENO, &termios_p);
  original_termios = termios_p;
  atexit(cleanup);
  termios_p.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &termios_p);
  int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
  original_flags = flags;
  fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}

// checks if a fd is ready for reading, with a timeout in milliseconds.
// Returns true if ready, false otherwise. prevent prevents unlimited
// blocking on read() calls.
// Uses poll() to wait for input availability.
bool pollKey(char &c, int timeoutMs) {
  pollfd pfd{};
  pfd.fd = STDIN_FILENO;
  pfd.events = POLLIN; // notify when input is available
  int result = poll(&pfd, 1, timeoutMs);
  if (result < 0)
    return false;
  if (result > 0 && (pfd.revents & POLLIN)) {
    ssize_t bytes = read(STDIN_FILENO, &c, 1);
    return bytes == 1;
  }
  return false;
}

// Restore terminal attributes and flags to their original state.
void cleanup() {
  tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
  fcntl(STDIN_FILENO, F_SETFL, original_flags);
}
} // namespace input
