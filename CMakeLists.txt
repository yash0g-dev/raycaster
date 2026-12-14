cmake_minimum_required(VERSION 3.16)

project(Raycaster LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(raycaster
    src/main.cpp
    src/input.cpp
    src/terminal.cpp
    src/game.cpp
    src/raycaster.cpp
    src/renderer.cpp
)

target_include_directories(raycaster PRIVATE include)

target_compile_options(raycaster PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
