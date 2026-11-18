#include "Game.h"
#include <algorithm>
#include <cmath>

namespace {
    const int LINE_SCORE[5] = { 0, 100, 300, 500, 800 };   // nhan them voi cap do
    const int START_DELAY = 500;
    const int MIN_DELAY = 80;
    const double SPEED_UP = 0.98;   // moi hang xoa duoc thi roi nhanh hon 2%
}

Game::Game(unsigned seed) : rng(seed) { reset(); }

void Game::reset() {
    board.init();
    score = 0;
    lines = 0;
    level = 1;
    over = false;
    paused = false;
    next.reset(randomBlock());
    spawn();
}

Block* Game::randomBlock() {
    std::uniform_int_distribution<int> pick(0, BLOCK_COUNT - 1);
    return createBlock(pick(rng));
}

void Game::spawn() {
    current = std::move(next);
    next.reset(randomBlock());
    x = (Board::W - Block::SIZE) / 2;
    y = 1;
    if (!board.canPlace(*current, x, y)) over = true;
}

bool Game::canMove(int dx, int dy) const {
    return board.canPlace(*current, x + dx, y + dy);
}

bool Game::moveLeft() {
    if (over || paused || !canMove(-1, 0)) return false;
    x--;
    return true;
}

bool Game::moveRight() {
    if (over || paused || !canMove(1, 0)) return false;
    x++;
    return true;
}

bool Game::rotate() {
    if (over || paused) return false;
    current->rotate();
    // Neu sat tuong hoac vuong khoi khac thi thu dich sang trai/phai mot chut.
    const int kicks[] = { 0, -1, 1, -2, 2 };
    for (int dx : kicks)
        if (canMove(dx, 0)) { x += dx; return true; }
    current->rotateBack();
    return false;
}

bool Game::softDrop() {
    if (over || paused) return false;
    if (canMove(0, 1)) { y++; return true; }
    lockAndClear();
    return false;
}

void Game::hardDrop() {
    if (over || paused) return;
    while (canMove(0, 1)) y++;
    lockAndClear();
}

void Game::tick() {
    if (over || paused) return;
    if (canMove(0, 1)) y++;
    else lockAndClear();
}

void Game::lockAndClear() {
    board.lock(*current, x, y);
    int removed = board.removeLines();
    if (removed > 0) {
        score += LINE_SCORE[std::min(removed, 4)] * level;
        lines += removed;
        level = lines / LINES_PER_LEVEL + 1;
    }
    spawn();
}

int Game::fallDelay() const {
    int delay = (int)(START_DELAY * std::pow(SPEED_UP, lines));
    return std::max(MIN_DELAY, delay);
}
