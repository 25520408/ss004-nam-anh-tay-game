# Game Design Document – one-page version

> Owner: Bùi Duy Bảo. Update this whenever the rules change.

| Item | Details |
| --- | --- |
| Title | **QuadStack** (chosen by a 5/5 team vote on 10/11/2026) |
| One-sentence pitch | A classic Tetris-style falling-block puzzle with a neon retro look, designed so extra mechanics (sand physics, deckbuilder cards, cylinder board, sacrifice and forge, RPG tower defense) can be switched on or off as optional modules. |
| Genre | Puzzle, based on Tetris |
| Target players | Tetris fans and puzzle players who want something new; people who like short sessions (10–15 minutes) but replay often. |
| Platform | PC (Windows, keyboard controls; the course build runs in a console window as `QuadStack.exe`). Mobile is a possible future extension. |
| Core loop | 1) A piece falls from the top and the player moves and rotates it. 2) The piece locks when it lands on the floor or another piece. 3) Full rows are cleared and the player scores points. 4) Every 10 lines cleared raises the level by 1 and pieces fall faster. 5) Repeat until the stack reaches the top. |
| What makes it different from Tetris | The Classic mode keeps the familiar rules (7 tetrominoes, rotate, drop, clear rows). The difference comes from 5 optional, independently toggled modules: **Sand/Jelly physics** (pieces melt into flowing grains), **Deckbuilder Roguelike** (pick 1 of 3 random cards every few lines, e.g. bomb piece, diagonal clear, x2 score), **Dynamic grid** (cylinder board that wraps left-right), **Sacrifice & Forge** (grind a falling piece into mana, then forge the exact piece needed), **Tetris-RPG / Tower defense** (each color is a resource; line clears trigger attacks on monsters). Planned modes: Classic, Roguelike, Sandbox. |
| Win and lose conditions | **Lose:** a new piece has no room to spawn, i.e. the stack reaches the top of the board. **Win:** there is no final win; the goal is to survive as long as possible and beat the high score (a "NEW RECORD" is shown when it is beaten). |
| Controls | `A` / `D` or `←` / `→`: move left / right. `W` or `↑`: rotate 90° clockwise. `S` / `X` or `↓`: soft drop (one cell). `Space`: hard drop. `P` or `Esc`: pause. `R`: restart. `Q`: back to menu (quit from menu). `↑` `↓` + `Enter`: choose menu buttons. `C`: hold piece (planned, not yet implemented). |

## Features

**Must have (first playable build):** falling pieces, movement and rotation; line clears and scoring; next-piece preview; levels that increase speed; game over when the stack reaches the top, with restart.

**Nice to have:** hold piece, ghost piece, high score, sound and visual effects, …

Status in release v0.2: all 6 must-have features are done. Ghost piece and high score are done. Hold piece and sound are not done yet.

## Balance parameters

| Parameter | Value | Notes |
| --- | --- | --- |
| Board size | 10 × 20 | Playfield with a border of `#` around it in code (22 × 12 array). |
| Fall speed at level 1 | 1.0 second per cell (1000 ms) | Each level is 0.1 s faster, minimum 0.1 s per cell (from level 10). In code: `max(100, 1000 - 10 × lines)` ms, so every cleared line also speeds up the fall by 10 ms. |
| Lines per level | 10 | Level = floor(lines / 10) + 1. |
| Points for 1/2/3/4 lines | 100 / 300 / 500 / 800 × level | Single / Double / Triple / Tetris. |
