#pragma once
#include <string_view>

namespace console_codes {
inline constexpr std::string_view CLEAR_SCREEN = "\033[2J";
inline constexpr std::string_view HIDE_CURSOR = "\033[?25l";
inline constexpr std::string_view SHOW_CURSOR = "\033[?25h";
inline constexpr std::string_view MOVE_CURSOR_HOME = "\033[H";
inline constexpr std::string_view MOVE_CURSOR_DOWN = "\033[B\033[1G";
inline constexpr std::string_view RESET_COLOR = "\033[0m";
inline constexpr std::string_view GRAY = "\033[38;5;";
}; // namespace console_codes

namespace terminal {
void init();
bool terminalSize(int &width, int &height);
bool pollResize(int &width, int &height);
void clearScreen();
void hideCursor();
void showCursor();
void moveCursorHome();
} // namespace terminal
