# Raycaster

A terminal-based 3D raycaster written in C++17 using Digital Differential Analysis (DDA) and ANSI 256-color grayscale + ASCII shading.

## Features

- DDA grid raycasting with perpendicular distance fisheye correction
- ASCII character and 256-color grayscale distance shading for walls, boundaries, and floors
- Directional wall shading based on surface normals
- Non-blocking raw terminal input via `termios` and `poll`
- Auto-detected terminal dimensions (falls back to `80x24`)

## Requirements

- C++17 compiler (`g++` or compatible)
- POSIX environment (Linux / macOS) with ANSI 256-color terminal support
- `make` or `cmake` (3.16+)

## Build & Run

Using `make`:

```bash
make
./game
```

Or build and run in one step:

```bash
make run
```

Using `cmake`:

```bash
cmake -B build
cmake --build build
./build/raycaster
```

## Controls

| Key | Action |
| --- | --- |
| `w` | Move forward |
| `s` | Move backward |
| `a` | Strafe left |
| `d` | Strafe right |
| `j` | Rotate left |
| `k` | Rotate right |
| `q` | Quit |

## Project Structure

```text
├── CMakeLists.txt
├── Makefile
├── include/
│   ├── game.hpp
│   ├── input.hpp
│   ├── raycaster.hpp
│   ├── renderer.hpp
│   └── terminal.hpp
└── src/
    ├── game.cpp
    ├── input.cpp
    ├── main.cpp
    ├── raycaster.cpp
    ├── renderer.cpp
    └── terminal.cpp
```

## License

This project is licensed under the [MIT License](LICENSE).
