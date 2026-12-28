# Tetris (C++ & SFML)

A modern Tetris clone built with **C++**, **CMake**, and **SFML**.  
Version 1.1.0 adds German pixel menus, landing and line effects, and separate music and sound controls. The macOS build saves preferences and records in `~/Library/Application Support/Tetris/`.

## Features

- Classic Tetris gameplay
- 7 Tetromino shapes (I, J, L, O, S, Z, T)
- Super Rotation System (SRS)
- Ghost piece
- Hold & Next queue system
- Visual rendering via **SFML**

## Screenshots

![Tetris Gamepplay](assets/images/tetris_screenshot.png)

## Build & Run

### macOS (Apple Silicon)

Open `Tetris-1.1.0-macOS.dmg` and drag the app into Applications. This local build is ad-hoc signed and targets macOS 27.3.

To build from source, install CMake and SFML 3 through Homebrew and use a C++17 compiler.

```bash
cmake -S . -B build/retro -DCMAKE_BUILD_TYPE=Release
cmake --build build/retro
ctest --test-dir build/retro --output-on-failure
open build/retro/tetris.app
(cd build/retro && cpack -G DragNDrop)
```

## Controls

| Key           | Action                    |
|---------------|---------------------------|
| ↑ / ↓, Enter  | Select and confirm menu items |
| ← / → in settings | Change volume in 10% steps |
| P / Esc       | Pause or resume |
| R             | Restart after game over |
| ← (Left)      | Move tetromino left       |
| → (Right)     | Move tetromino right      |
| ↑ (Up)        | Rotate clockwise          |
| ↓ (Down)      | Soft drop                 |
|   (Space)     | Hard drop                 |
| C             | Hold / Swap tetromino     |
| X             | Rotate counterclockwise   |

## License

This project is licensed under the MIT License – see LICENSE for details.
