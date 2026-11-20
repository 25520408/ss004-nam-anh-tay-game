# Code Structure

> Owner: Nguyễn Minh Gia Bảo (Gameplay Programmer).
> Covers the Notion task "Đọc code khởi tạo: ngôn ngữ, cấu trúc, file nào làm gì".

## 1. The lecturer's starter code (`starter/Tetris.cpp`)

Kept unchanged in `starter/` so the team and the lecturer can compare it with our version.

| Item | Details |
| --- | --- |
| Language | C++, console program, Windows only (`conio.h`, `system("cls")`, `_sleep`) |
| How to run | `g++ starter/Tetris.cpp -o tetris.exe` then `tetris.exe` |
| Structure | One file, global variables, no classes |
| Real controls | `a` left, `d` right, `x` soft drop, `q` quit. **There is no rotate key.** |

### What each part does

| Name | Role |
| --- | --- |
| `board[H][W]`, `H = 20`, `W = 15` | The play field, border cells are `'#'`, empty cells are `' '` |
| `blocks[][4][4]` | Block shapes, each in a 4×4 box |
| `x, y, b` | Position and index of the falling block |
| `canMove(dx, dy)` | Checks whether the block can move by (dx, dy) |
| `block2Board()` / `boardDelBlock()` | Writes / erases the falling block on the board every frame |
| `initBoard()` | Fills the board and draws the border |
| `draw()` | Clears the screen and prints the board |
| `removeLine()` | Removes full rows (the lecturer asks the team to write this in week 2) |
| `main()` | Loop: read a key, move the block down, lock it, spawn a new one, sleep 500 ms |

### Issues found while reading and running it

| # | Issue | Effect | Fixed in |
| --- | --- | --- | --- |
| 1 | `blocks` has 16 entries (I twice, O seven times) but `b = rand() % 7` only picks the first 7 | Almost every block is an O; T, S, Z, J, L never appear | `createBlock()` picks one of 7 block classes |
| 2 | No rotate function | Cannot rotate | `Block::rotate()` (polymorphism) |
| 3 | New block spawns at `y = 0`, on top of the border row | A vertical I block overwrites `'#'` and `boardDelBlock()` then erases it, leaving a hole in the top border | Spawn at `y = 1`, the board keeps only locked blocks |
| 4 | `removeLine()` copies row 0 into row 1 | After a line clear row 1 becomes a wall of `'#'` | `Board::removeLines()` shifts only the play area |
| 5 | No game over check | When the stack reaches the top the loop keeps running | `Game::spawn()` sets game over |
| 6 | Cells are one character wide | The board looks like a tall rectangle | Every cell is drawn with 2 characters |
| 7 | `system("cls")` every frame | Screen flickers | Draw by moving the cursor (`SetConsoleCursorPosition`) |
| 8 | Missing `<cstdlib>`, `<ctime>`; `_sleep` is deprecated | Compiler warnings, not portable | Proper headers, `Sleep()` |
| 9 | No score, level, next block, menu or restart | Missing the must-have features in the GDD | `Game`, `Renderer` |

## 2. Our version

### Files

| File | Responsibility |
| --- | --- |
| `src/Block.h/.cpp` | Abstract `Block` class and one subclass per block (`IBlock`, `OBlock`, `TBlock`, `SBlock`, `ZBlock`, `JBlock`, `LBlock`) |
| `src/Board.h/.cpp` | `Board`: 10×20 field inside a border, collision check, locking, line clearing |
| `src/Game.h/.cpp` | `Game`: rules only (spawn, move, rotate, drop, score, level, speed, pause, game over). No screen code, so it can be tested |
| `src/Console.h/.cpp` | Windows console helpers: cursor, colours, keyboard |
| `src/Renderer.h/.cpp` | Draws the screens from report section 3.8: menu, help, high score, play screen (keys left, board middle, info right), clear flash, level banner, pause and game over |
| `src/main.cpp` | Menu → play loop → game over → back to menu; loads and saves the high score |
| `tests/test_game.cpp` | Tests for `Block`, `Board`, `Game` |
| `starter/Tetris.cpp` | Lecturer's original code, for reference only (not built) |

### Class diagram

```mermaid
classDiagram
    class Block {
        <<abstract>>
        #char shape[4][4]
        #char sym
        +cell(row, col) char
        +filled(row, col) bool
        +rotate() virtual
        +rotateBack() virtual
        +clone() Block* virtual
    }
    Block <|-- IBlock : rotates in 4x4
    Block <|-- OBlock : rotate does nothing
    Block <|-- TBlock
    Block <|-- SBlock
    Block <|-- ZBlock
    Block <|-- JBlock
    Block <|-- LBlock

    class Board {
        -char cells[22][12]
        +canPlace(block, x, y) bool
        +lock(block, x, y)
        +removeLines() int
    }

    class Game {
        -Board board
        -unique_ptr~Block~ current
        -unique_ptr~Block~ next
        -int x, y, score, lines, level
        +tick()
        +moveLeft() / moveRight()
        +rotate()
        +softDrop() / hardDrop()
        +fallDelay() int
    }

    Game *-- Board
    Game o-- Block
    Renderer ..> Game : reads
    main ..> Game : drives
    main ..> Renderer
    main ..> Console
```

### Game loop

```mermaid
flowchart TD
    A[Menu] -->|Enter| B[Read key]
    A -->|Q| Z[Exit]
    B --> C{Key?}
    C -->|move / rotate / drop| D[Update Game]
    C -->|P| P[Pause / resume]
    C -->|R| R[Reset game]
    C -->|Q| A
    C -->|none| E
    D --> E{Fall time reached?}
    P --> E
    R --> E
    E -->|yes| F[tick: move down or lock]
    F --> G[removeLines, add score, speed up]
    G --> H{New block fits?}
    H -->|no| O[Game over, R to play again]
    H -->|yes| I[Draw]
    E -->|no| I
    I --> B
```

### Where the starter functions went

| Starter | Our version |
| --- | --- |
| `canMove(dx, dy)` | `Game::canMove()` → `Board::canPlace()` |
| `block2Board()` | `Board::lock()` |
| `boardDelBlock()` | Not needed: the falling block is drawn on top of the board, not written into it |
| `initBoard()` | `Board::init()` |
| `draw()` | `renderer::drawGame()` |
| `removeLine()` | `Board::removeLines()` |
| `struct`/`char blocks[][4][4]` | `class Block` and its subclasses (week 3 requirement) |

## 3. Requirements checklist

| Requirement | Source | Where |
| --- | --- | --- |
| `removeLine()` | Lecturer, week 2 | `Board::removeLines()` |
| Square cells and border | Lecturer, week 2 | `Renderer.cpp`, `drawCell()` |
| Rotation | Lecturer, week 2 | `Game::rotate()`, `Block::rotate()` |
| Fall faster after every line clear | Lecturer, week 2 | `Game::fallDelay()`: 1000 ms − 10 ms per line, at least 100 ms (matches report section 3.5: 0.1 s faster per level) |
| `class Blocks` with polymorphic rotation | Lecturer, week 3 | `Block` + 7 subclasses, `rotate()` is `virtual` |
| Falling, moving, rotating | GDD must-have | `Game` |
| Line clears and scoring 100/300/500/800 × level | GDD must-have | `Game::lockAndClear()` |
| Next-block preview | GDD must-have | `Renderer.cpp`, `drawNext()` |
| Level up every 10 lines | GDD must-have | `Game::LINES_PER_LEVEL` |
| Game over at the top, restart | GDD must-have | `Game::spawn()`, `R` key |
| Menu with 4 buttons, ↑ ↓ + Enter | Report 3.8 | `renderer::drawMenu()`, `main()` |
| Play screen: keys left, TIẾP THEO / ĐIỂM / CẤP ĐỘ / SỐ HÀNG right | Report 3.8 | `renderer::drawGame()` |
| Cleared rows flash white 0.2 s, "CẤP N!" on level up | Report 3.8 | `Game::takeClearFlash()`, `play()` |
| Pause with P or Esc | Report 3.8 | `Console.cpp` |
| Game over: grey-out, THUA RỒI! box, KỶ LỤC MỚI!, Chơi lại / Về menu | Report 3.8 | `renderer::drawGameOver()`, `gameOver()` |
| High score shown in the menu | Report 3.8 | `highscore.txt`, `loadBest()` / `saveBest()` |

Not done yet: hold piece (GIỮ box), ghost piece, sound. The console cannot match the 1280×720 Figma look exactly (fonts, 24-bit colours, sprites); a graphics version would be a separate decision for the team.
