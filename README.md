# Raycaster

A terminal-based 3D raycaster written in C++17 using Digital Differential Analysis (DDA) and ANSI 256-color grayscale + ASCII shading.

## Screenshots

| 3D View & Minimap | Corner Shading & Minimap |
| :---: | :---: |
| ![3D view with minimap](assets/gameplay.png) | ![Corner shading and minimap](assets/gameplay2.png) |

| Full-Screen Map (`m`) |
| :---: |
| ![Full-screen map overlay](assets/fullmap.png) |

## Features

- DDA grid raycasting with perpendicular distance fisheye correction
- ASCII character and ANSI 256-color grayscale distance shading for walls, boundaries, and floors
- Directional wall shading based on surface normals
- Top-right minimap and full-screen map overlay highlighting the player (`@`) and field-of-view cone
- Axis-separated wall collision for smooth sliding movement with strafing
- Non-blocking raw terminal input via `termios` and `poll`
- Auto-detected terminal dimensions (falls back to `80x24`) with live `SIGWINCH` resize handling
- Single-write buffered frame rendering to minimize flicker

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
| `m` / `M` | Toggle full-screen map |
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
