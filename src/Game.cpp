#include "Game.h"
#include "SoundManager.h"
#include <algorithm>

namespace {
    const int LINE_SCORE[5] = { 0, 100, 300, 500, 800 };   // nhan them voi cap do
    const int START_DELAY = 1000;   // cap 1: 1 giay roi 1 o
    const int STEP_PER_LINE = 10;   // moi hang xoa duoc nhanh them 10 ms, tuc 0,1 giay moi cap
    const int MIN_DELAY = 100;      // tu cap 10 tro di
}

Game::Game(unsigned seed) : rng(seed) {
    SoundManager::init();           // AM THANH: mo file mot lan khi tao game
    reset();
}

void Game::reset() {
    board.init();
    score = 0;
    lines = 0;
    level = 1;
    over = false;
    paused = false;
    flashRows.clear();
    next.reset(randomBlock());
    spawn();
    SoundManager::playMusic();      // AM THANH: bat nhac nen khi bat dau / choi lai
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
    if (!board.canPlace(*current, x, y)) {
        over = true;
        SoundManager::stopMusic();          // AM THANH: thua thi tat nhac nen
        SoundManager::play("gameover");     // AM THANH: phat tieng thua
    }
}

bool Game::canMove(int dx, int dy) const {
    return board.canPlace(*current, x + dx, y + dy);
}

bool Game::moveLeft() {
    if (over || paused || !canMove(-1, 0)) return false;
    x--;
    SoundManager::play("move");             // AM THANH
    return true;
}

bool Game::moveRight() {
    if (over || paused || !canMove(1, 0)) return false;
    x++;
    SoundManager::play("move");             // AM THANH
    return true;
}

bool Game::rotate() {
    if (over || paused) return false;
    current->rotate();
    // Neu sat tuong hoac vuong khoi khac thi thu dich sang trai/phai mot chut.
    const int kicks[] = { 0, -1, 1, -2, 2 };
    for (int dx : kicks)
        if (canMove(dx, 0)) {
            x += dx;
            SoundManager::play("rotate");   // AM THANH
            return true;
        }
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
    SoundManager::play("drop");             // AM THANH: khoi cham day
    flashRows = board.fullRows();
    if (!flashRows.empty()) flashBoard = board;
    int removed = board.removeLines();
    if (removed > 0) {
        int oldLevel = level;
        score += LINE_SCORE[std::min(removed, 4)] * level;
        lines += removed;
        level = lines / LINES_PER_LEVEL + 1;
        SoundManager::play(removed >= 4 ? "tetris" : "clear");  // AM THANH: 4 hang la tetris
        if (level > oldLevel)
            SoundManager::play("levelup");                      // AM THANH: len cap
    }
    spawn();
}

bool Game::takeClearFlash(Board& before, std::vector<int>& rows) {
    if (flashRows.empty()) return false;
    before = flashBoard;
    rows.swap(flashRows);
    flashRows.clear();
    return true;
}

int Game::fallDelay() const {
    return std::max(MIN_DELAY, START_DELAY - STEP_PER_LINE * lines);
}

int Game::ghostY() const {
    int gy = y;
    while (board.canPlace(*current, x, gy + 1)) gy++;
    return gy;
}
