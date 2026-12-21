# Minesweeper

Minesweeper in C++, with two versions: an SDL2 GUI and a terminal version. They share the same game logic (`Board` and `Cell` in `src/`), so the GUI and terminal code only handle input and drawing.

The GUI has three levels (Easy is 10×10 with 10 mines, Medium is 16×16 with 40, Hard is 22×22 with 99), a mines-left counter and a timer. The terminal version has easy, medium and hard.

<p>
  <img src="docs/images/gui.png" alt="GUI version mid-game" width="300">
  <img src="docs/images/terminal.png" alt="Terminal version on Medium difficulty" width="340">
</p>

## Building

You need a C++17 compiler, CMake, and SDL2 + SDL2_ttf for the GUI. On a Mac:

```bash
brew install cmake sdl2 sdl2_ttf
```

I set up a make file to easily compile and run the different versions:

| Command             | What it does                    |
| ------------------- | ------------------------------- |
| `make gui`          | Build the GUI                   |
| `make terminal`     | Build the terminal version      |
| `make run-gui`      | Build and run the GUI           |
| `make run-terminal` | Build and run the terminal one  |
| `make clean`        | Delete `build/`                 |

Run things from the repo root.

## Playing

**GUI:** pick a level with the buttons at the top. Left click opens a cell, right click places or removes a flag. Mines left are shown top left and the timer top right. Click the smiley to start a new game. When the game ends the window stays open on the final board and shows whether you won or lost. Close the window to quit.

**Terminal:** pick a difficulty (E is 10×10 with 10 mines, M is 16×16 with 40, H is 22×22 with 99), then enter moves as `row col` followed by `O` to open or `F` to flag. `U` is an unopened cell. Type `100 100` to quit.


## Project structure

```
.
├── CMakeLists.txt
├── Makefile
├── assets/fonts/      # Roboto + its license
├── docs/images/       # screenshots for this readme
└── src/
    ├── cell.h/.cpp    # a single cell
    ├── board.h/.cpp   # the game logic
    ├── gui.cpp        # SDL2 version
    └── terminal.cpp   # terminal version
```

## Font

The GUI uses Roboto Medium (Copyright 2011 Google Inc.), licensed under Apache 2.0. The license is in `assets/fonts/LICENSE.txt`.
