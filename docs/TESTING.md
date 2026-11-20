# Testing & Bug Reports

> Owner: Hoàng Thanh Duy (QA).

## Pre-merge checklist

- [ ] The game launches and reaches the play screen.
- [ ] Pieces fall, move left and right, and rotate correctly.
- [ ] Line clears and scoring are correct.
- [ ] Speed increases when the level goes up.
- [ ] Game over triggers at the top and restart works.
- [ ] The ghost piece shows where the falling piece will land and moves with it.
- [ ] Colors, block shading and rounded frames look right (no broken characters, nothing cut off at 80x25).
- [ ] No new issues in unrelated areas.

Record each result as **PASS**, **FAIL** (with a description) or **NOT RUN** (with a reason).

## Reporting bugs

Open a GitHub issue with the **Bug report** template, or add it to the Bug tracker on Notion. Include steps to reproduce, expected result, actual result, and a screenshot or video.

## Starter code status

- **Run status:** Compiles and reaches the play screen, but is currently unplayable due to severe performance and game-loop bugs.
- **Issues found on first run:**
  1. **Severe lag / slow execution:** The game runs extremely slowly (very low frame/tick rate).
  2. **High input delay:** Keyboard controls (moving and rotating pieces) respond with significant latency.
  3. **Game cannot end:** The game over condition does not trigger when blocks reach the top of the board.
