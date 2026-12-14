#pragma once

namespace input {
void init();
bool pollKey(char &c, int timeoutMs);
void cleanup();
} // namespace input
