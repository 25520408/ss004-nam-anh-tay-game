# [QuadStack]

A puzzle game inspired by Tetris, built by team **Năm Anh Tày** for **SS004.R11** at the University of Information Technology (UIT), VNU-HCM.
The project starts from the starter code provided by our lecturer.

## Team

| Name | Student ID | Role |
| --- | --- | --- |
| Trịnh Nguyễn Đông Dương | 25520408 | Team Lead / Producer |
| Bùi Duy Bảo | 25520120 | Game Designer |
| Hoàng Thanh Duy | 25520417 | Secretary & QA |
| Nguyễn Minh Gia Bảo | 25520148 | Gameplay Programmer |
| Nguyễn Minh Thành | 25521709 | Art & UI |

## Getting started

QuadStack is a C++ console game for **Windows**, built on the lecturer's starter code.

1. **Install a C++ compiler.** Any MinGW-w64 `g++` that supports C++17 works, for example [MSYS2](https://www.msys2.org) (`pacman -S mingw-w64-ucrt-x86_64-gcc`) or the one bundled with Dev-C++ / Code::Blocks. Check with `g++ --version`.
2. **Get the code.**
   ```bash
   git clone https://github.com/25520408/ss004-nam-anh-tay-game.git
   cd ss004-nam-anh-tay-game
   ```
3. **Build.** Run `build.bat`, or the command it runs:
   ```bash
   g++ -std=c++17 -O2 -o build/QuadStack.exe src/*.cpp
   ```
4. **Play.** Run `build\QuadStack.exe` in Command Prompt, PowerShell or Windows Terminal. Make the window at least 80 × 25 characters. Windows Terminal shows the Vietnamese text best.
5. **Run the tests.** `build.bat test` (the rules have no Windows code, so the tests also build with `g++` on Linux and macOS).

### Controls

| Key | Action |
| --- | --- |
| `A` / `←` | Move left |
| `D` / `→` | Move right |
| `W` / `↑` | Rotate |
| `S`, `X` / `↓` | Soft drop |
| `Space` | Hard drop |
| `P` / `Esc` | Pause / resume |
| `R` | Restart |
| `Q` | Back to menu |
| `↑` `↓` + `Enter` | Choose in the menu and on the game over screen |

### Rules

- The board is 10 × 20. Clearing 1 / 2 / 3 / 4 lines at once scores 100 / 300 / 500 / 800 × level.
- Every 10 lines the level goes up. Blocks start at 1 cell per second and fall 10 ms faster after every cleared line (0.1 s per level), down to 0.1 s from level 10.
- The game ends when a new block has no room at the top.
- The best score is saved in `highscore.txt` in the folder you run the game from, and shown in the menu (Điểm cao).

## Project structure

```
src/          game source code (see docs/CODE_STRUCTURE.md)
  Block.*       Block class and the 7 block types (polymorphic rotation)
  Board.*       10x20 board, collisions, line clears
  Game.*        game rules: score, level, speed, game over
  Console.*     Windows console: cursor, colours, keyboard
  Renderer.*    menu, help, high score, play screen, game over (report 3.8)
  main.cpp      program entry, game loop
starter/      the lecturer's original Tetris.cpp, kept for reference (not built)
tests/        rule tests (tests/test_game.cpp)
assets/       sprites, audio and fonts
docs/         design document, code structure, art guide, testing guide, roadmap
  report/       LaTeX sections to paste into the Overleaf report
.github/      pull request and issue templates, CI workflow
build.bat     build the game or run the tests on Windows
```

## Documentation

- [Game Design Document](docs/GDD.md)
- [Code structure and starter code review](docs/CODE_STRUCTURE.md)
- [Art guide and file naming](docs/ART.md)
- [Testing and bug reports](docs/TESTING.md)
- [Roadmap](docs/ROADMAP.md)
- [Git workflow and contribution guide](CONTRIBUTING.md)

## Team links

- Task tracking: Notion (link pinned in our Slack channel)
- Communication: Slack – SS004.R11
- Report: Overleaf
