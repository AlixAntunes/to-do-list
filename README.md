# To-do-list

Simple to-do-list with file exporting.
Developed and tested on Linux Mint 22.2

![alt text](img/to-do-list.png?raw=true)

## Features

- Add items
- Mark items as completed (checkbox)
- Generate a text file with the list content

## Dependencies

- C compiler (GCC or Clang)
- CMake 3.15+
- Linux only: `sudo apt install build-essential git cmake libgl1-mesa-dev libx11-dev libxrandr-dev libxi-dev libxcursor-dev libxinerama-dev`

## Build and run

```
cmake -B build
cmake --build build
./build/list
```