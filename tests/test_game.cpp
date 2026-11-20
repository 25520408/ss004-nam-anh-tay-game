// Kiem thu phan luat choi (Block, Board, Game). Khong can console nen chay duoc o moi may.
// Bien dich: g++ -std=c++17 -Isrc tests/test_game.cpp src/Block.cpp src/Board.cpp src/Game.cpp
#include <cstdio>
#include <string>
#include "Block.h"
#include "Board.h"
#include "Game.h"

static int failed = 0, passed = 0;

#define CHECK(cond) do { \
    if (cond) passed++; \
    else { failed++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } \
} while (0)

static std::string shapeOf(const Block& b) {
    std::string s;
    for (int i = 0; i < Block::SIZE; i++)
        for (int j = 0; j < Block::SIZE; j++) s += b.cell(i, j);
    return s;
}

static int countCells(const Block& b) {
    int n = 0;
    for (int i = 0; i < Block::SIZE; i++)
        for (int j = 0; j < Block::SIZE; j++) n += b.filled(i, j);
    return n;
}

static void fillRow(Board& board, int row, int gapCol = -1) {
    for (int j = 1; j < Board::W - 1; j++) board.set(row, j, j == gapCol ? ' ' : 'X');
}

static void testBlocksHaveFourCells() {
    for (int t = 0; t < BLOCK_COUNT; t++) {
        Block* b = createBlock(t);
        for (int r = 0; r < 4; r++) { CHECK(countCells(*b) == 4); b->rotate(); }
        delete b;
    }
}

static void testRotateFourTimesGivesSameShape() {
    for (int t = 0; t < BLOCK_COUNT; t++) {
        Block* b = createBlock(t);
        std::string start = shapeOf(*b);
        for (int r = 0; r < 4; r++) b->rotate();
        CHECK(shapeOf(*b) == start);
        delete b;
    }
}

static void testRotateBackUndoesRotate() {
    for (int t = 0; t < BLOCK_COUNT; t++) {
        Block* b = createBlock(t);
        std::string start = shapeOf(*b);
        b->rotate();
        b->rotateBack();
        CHECK(shapeOf(*b) == start);
        delete b;
    }
}

static void testPolymorphicRotate() {
    Block* o = createBlock(BLOCK_O);
    std::string before = shapeOf(*o);
    o->rotate();
    CHECK(shapeOf(*o) == before);           // O xoay khong doi

    Block* i = createBlock(BLOCK_I);
    i->rotate();                            // I nam ngang -> dung doc o cot 2
    CHECK(i->filled(0, 2) && i->filled(1, 2) && i->filled(2, 2) && i->filled(3, 2));
    delete o;
    delete i;
}

static void testRemoveLinesKeepsBorder() {
    Board board;
    fillRow(board, Board::H - 2);
    fillRow(board, Board::H - 3);
    board.set(Board::H - 4, 1, 'X');

    CHECK(board.removeLines() == 2);
    CHECK(board.at(Board::H - 2, 1) == 'X');    // khoi phia tren roi xuong
    CHECK(board.at(Board::H - 2, 2) == ' ');
    for (int j = 0; j < Board::W; j++) CHECK(board.at(0, j) == '#');   // vien tren con nguyen
    for (int j = 1; j < Board::W - 1; j++) CHECK(board.at(1, j) == ' ');
}

static void testRowWithGapIsNotRemoved() {
    Board board;
    fillRow(board, Board::H - 2, 5);
    CHECK(board.removeLines() == 0);
}

static void testCanPlaceRespectsWallsAndBlocks() {
    Board board;
    OBlock o;                                  // o chiem cot 1-2, hang 0-1 trong o 4x4
    CHECK(board.canPlace(o, 0, 1));
    CHECK(!board.canPlace(o, -1, 1));          // dam vao vien trai
    CHECK(!board.canPlace(o, 0, 0));           // dam vao vien tren
    CHECK(!board.canPlace(o, 0, Board::H - 2)); // dam vao vien duoi
    board.set(5, 2, 'X');
    CHECK(!board.canPlace(o, 1, 4));
}

static void testClearLineScoresAndSpeedsUp() {
    Game game(1);
    Board& board = game.boardForTest();
    fillRow(board, Board::H - 2, 1);           // con trong o cot 1

    IBlock* i = new IBlock();
    i->rotate();                               // dung doc o cot 2 cua o 4x4
    game.setCurrent(i, -1, Board::H - 5);      // cot 2 cua o 4x4 = cot 1 cua bang

    int before = game.fallDelay();
    game.hardDrop();

    CHECK(game.getLines() == 1);
    CHECK(game.getScore() == 100);
    CHECK(game.fallDelay() < before);          // moi lan xoa hang thi roi nhanh hon
}

static void testLevelUpEveryTenLines() {
    Game game(2);
    CHECK(game.fallDelay() == 1000);          // cap 1: 1 giay moi o
    for (int k = 0; k < 10; k++) {
        Board& board = game.boardForTest();
        board.init();
        fillRow(board, Board::H - 2, 1);
        IBlock* i = new IBlock();
        i->rotate();
        game.setCurrent(i, -1, Board::H - 5);
        game.hardDrop();
    }
    CHECK(game.getLines() == 10);
    CHECK(game.getLevel() == 2);
    CHECK(game.fallDelay() == 900);           // moi cap nhanh them 0,1 giay
}

static void testClearFlashGivesRowsOnce() {
    Game game(9);
    Board& board = game.boardForTest();
    fillRow(board, Board::H - 2, 1);
    IBlock* i = new IBlock();
    i->rotate();
    game.setCurrent(i, -1, Board::H - 5);
    game.hardDrop();

    Board before;
    std::vector<int> rows;
    CHECK(game.takeClearFlash(before, rows));
    CHECK(rows.size() == 1 && rows[0] == Board::H - 2);
    CHECK(before.isFull(Board::H - 2));       // ban sao truoc khi xoa con hang day
    CHECK(!game.takeClearFlash(before, rows)); // chi lay duoc mot lan
}

static void testSpeedStopsAtLevelTen() {
    Game game(8);
    for (int k = 0; k < 95; k++) {
        Board& board = game.boardForTest();
        board.init();
        fillRow(board, Board::H - 2, 1);
        IBlock* i = new IBlock();
        i->rotate();
        game.setCurrent(i, -1, Board::H - 5);
        game.hardDrop();
    }
    CHECK(game.getLevel() == 10);
    CHECK(game.fallDelay() == 100);           // nhanh nhat 0,1 giay tu cap 10
}

static void testFourLinesScoreTimesLevel() {
    Game game(3);
    Board& board = game.boardForTest();
    for (int r = Board::H - 5; r <= Board::H - 2; r++) fillRow(board, r, 1);
    IBlock* i = new IBlock();
    i->rotate();
    game.setCurrent(i, -1, 1);
    game.hardDrop();
    CHECK(game.getLines() == 4);
    CHECK(game.getScore() == 800);
}

static void testGameOverWhenSpawnBlocked() {
    Game game(4);
    Board& board = game.boardForTest();
    for (int r = 1; r < Board::H - 1; r++) fillRow(board, r, 10);   // chua cot 10 de khong bi xoa hang
    game.tick();                               // khoi hien tai khoa lai, khoi moi khong co cho
    CHECK(game.isOver());

    game.reset();
    CHECK(!game.isOver());
    CHECK(game.getScore() == 0);
}

static void testMovesStopAtWalls() {
    Game game(5);
    int moves = 0;
    while (game.moveLeft()) moves++;
    CHECK(moves > 0);
    CHECK(!game.moveLeft());
    while (game.moveRight()) {}
    CHECK(!game.moveRight());
}

static void testPauseBlocksInput() {
    Game game(6);
    int x = game.getX();
    game.togglePause();
    CHECK(!game.moveLeft());
    CHECK(game.getX() == x);
    game.togglePause();
    CHECK(game.moveLeft());
}

static int bottomRow(const Block& b) {
    int bottom = 0;
    for (int i = 0; i < Block::SIZE; i++)
        for (int j = 0; j < Block::SIZE; j++) if (b.filled(i, j)) bottom = i;
    return bottom;
}

static void testGhostLandsOnFloor() {
    Game game(8);
    const Board& board = game.getBoard();
    int gy = game.ghostY();
    CHECK(gy >= game.getY());
    CHECK(board.canPlace(game.getCurrent(), game.getX(), gy));
    CHECK(!board.canPlace(game.getCurrent(), game.getX(), gy + 1));
    CHECK(gy + bottomRow(game.getCurrent()) == Board::H - 2);   // cham hang cuoi cua vung choi
}

static void testGhostStopsOnBlocks() {
    Game game(9);
    fillRow(game.boardForTest(), 15, 1);       // hang 15 gan day, chi trong cot 1
    for (int r = 16; r < Board::H - 1; r++) fillRow(game.boardForTest(), r, 1);
    while (game.moveRight()) {}                // khoi sat tuong phai, xa cot trong
    int gy = game.ghostY();
    CHECK(gy + bottomRow(game.getCurrent()) == 14);   // dung ngay tren hang 15
    int before = game.getY();
    game.ghostY();
    CHECK(game.getY() == before);              // chi tinh, khong lam khoi roi
}

int main() {
    testBlocksHaveFourCells();
    testRotateFourTimesGivesSameShape();
    testRotateBackUndoesRotate();
    testPolymorphicRotate();
    testRemoveLinesKeepsBorder();
    testRowWithGapIsNotRemoved();
    testCanPlaceRespectsWallsAndBlocks();
    testClearLineScoresAndSpeedsUp();
    testLevelUpEveryTenLines();
    testSpeedStopsAtLevelTen();
    testClearFlashGivesRowsOnce();
    testFourLinesScoreTimesLevel();
    testGameOverWhenSpawnBlocked();
    testMovesStopAtWalls();
    testPauseBlocksInput();
    testGhostLandsOnFloor();
    testGhostStopsOnBlocks();

    printf("%d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
