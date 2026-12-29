# Tetris (C++ & SFML)

A modern Tetris clone built with **C++**, **CMake**, and **SFML**.

## Features

- Classic Tetris gameplay
- 7 Tetromino shapes (I, J, L, O, S, Z, T)
- Super Rotation System (SRS)
- Ghost piece
- Hold a piece and preview the next 5 pieces
- Soft drop and hard drop
- Score tracking and a new level every 10 lines
- German retro pixel menus for the main screen, pause, settings and game over
- Automatic pause when the game window loses focus
- Short animations for hard drops, landings and line clears
- Separate volume controls for music and sound effects
- Adjustable sideways movement sensitivity (1–10, default 5)
- Automatically saved high score and settings
- Visual rendering via **SFML**

On macOS, the game saves your high score and settings in `~/Library/Application Support/Tetris/`.

## Screenshots

| Main menu | Gameplay |
| --- | --- |
| ![Tetris main menu](assets/images/tetris_menu.png) | ![Tetris gameplay](assets/images/tetris_screenshot.png) |

## Build & Run

### macOS (Apple Silicon)

Open `Tetris-1.1.1-macOS.dmg` and drag the app into Applications. This local build is ad-hoc signed and targets macOS 27.3.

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
| ← / → in settings | Adjust volume or movement sensitivity |
| Esc in settings | Return to the previous menu |
| P / Esc       | Pause or resume |
| R             | Restart after game over |
| ← (Left)      | Move tetromino left       |
| → (Right)     | Move tetromino right      |
| ↑ (Up)        | Rotate clockwise          |
| ↓ (Down)      | Soft drop                 |
| Space         | Hard drop                 |
| C             | Hold / Swap tetromino     |
| X             | Rotate counterclockwise   |

Tap ← or → to move one cell. Hold the key to keep moving. At higher sensitivity, the piece moves again sooner and travels faster.

## License

This project is licensed under the MIT License – see LICENSE for details.
