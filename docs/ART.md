# Art Guide

> Owner: Nguyễn Minh Thành.

## Style

- Visual style: retro neon look on a dark background, rendered in the Windows console with Unicode characters.
  - Blocks are two characters wide and shaded: the upper half is 35% lighter and the bottom-right corner is 30% darker than the base colour (half-block characters `▀`).
  - Frames have rounded corners (`╭ ╮ ╰ ╯`) with the title on the top border.
  - The title logo uses the "ANSI Shadow" letter style. Each letter takes the colour of one piece (I, O, T, S, Z, J, L), and its shadow is 55% darker.
  - The ghost piece (landing preview) is drawn with `░░` in the colour of the falling piece.
- Main colour palette: from the Figma design by Minh Thành, implemented in `src/Console.cpp` (`rgbOf`). On consoles without 24-bit colour the game falls back to the standard 16-colour console palette.

| Role | Hex | Used for |
| --- | --- | --- |
| Background | `#0F1020` | Game background |
| Board background | `#1A1B2E` | Play field |
| Grid | `#2E3050` | Grid dots |
| Frame / grey | `#5A5C70` | Frame borders, blocks greyed out after losing |
| Secondary text | `#9A9CB8` | Labels, hints |
| Primary text | `#F2F2F2` | Main text |
| Accent | `#FFD23F` | Selected button, score |
| Frame title | `#33D6FF` | Frame titles |
| Game over | `#C9304A` | "THUA RỒI!" box |
| Piece I | `#33D6FF` | |
| Piece O | `#FFD23F` | |
| Piece T | `#B266FF` | |
| Piece S | `#4CD964` | |
| Piece Z | `#FF4D6D` | |
| Piece J | `#3D7BFF` | |
| Piece L | `#FF9F1C` | |

- Fonts: Consolas, 20 px, requested at start-up by `src/Console.cpp` and restored on exit. Consolas is a Microsoft font installed with Windows. It is not bundled in this repository, so no font licence needs to be listed.

## File naming

`type_name_state.png`, lowercase, no accents, words joined with underscores.

| Type | Example |
| --- | --- |
| Blocks | `block_i_cyan.png` |
| UI | `ui_button_play_hover.png` |
| Backgrounds | `bg_menu.png` |
| Audio | `sfx_line_clear.wav`, `music_main.mp3` |

The game renders in the console, so only audio files exist so far. The image rows above are kept as the naming rule for future assets. Background music is `.mp3` because the Windows MCI player used by the game does not play `.ogg`.

## Asset sources

Every external image or sound must be listed here with its source and licence.

| File | Source | Licence |
| --- | --- | --- |
| `sfx_move.wav`, `sfx_rotate.wav`, `sfx_drop.wav`, `sfx_line_clear.wav`, `sfx_tetris.wav`, `sfx_level_up.wav`, `sfx_game_over.wav` | Synthesised by `tools/make_sounds.py` (square, triangle and sine waves). No third-party samples. | Original work by the team |
| `music_main.mp3` | Original loop synthesised by the same script. | Original work by the team |
