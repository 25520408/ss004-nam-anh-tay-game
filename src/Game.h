#pragma once
#include <memory>
#include <random>
#include "Board.h"
#include "Block.h"

// Luat choi: khoi roi, di chuyen, xoay, xoa hang, tinh diem, len cap, thua.
// Khong in ra man hinh, nen co the kiem thu rieng (xem tests/).
class Game {
public:
    static const int LINES_PER_LEVEL = 10;

    explicit Game(unsigned seed);

    void reset();
    void tick();          // khoi roi xuong 1 o (goi theo nhip fallDelay)
    bool moveLeft();
    bool moveRight();
    bool rotate();
    bool softDrop();
    void hardDrop();
    void togglePause() { if (!over) paused = !paused; }

    int fallDelay() const;          // mili giay cho moi buoc roi
    int ghostY() const;             // hang ma khoi dang roi se cham day (khoi bong)

    const Board& getBoard() const { return board; }
    const Block& getCurrent() const { return *current; }
    const Block& getNext() const { return *next; }
    int getX() const { return x; }
    int getY() const { return y; }
    int getScore() const { return score; }
    int getLines() const { return lines; }
    int getLevel() const { return level; }
    bool isOver() const { return over; }
    bool isPaused() const { return paused; }

    // Sau mot lan xoa hang, tra ve (mot lan) bang choi truoc khi xoa va cac hang da day,
    // de man hinh ve hieu ung nhay trang. Luat choi van xoa hang ngay lap tuc.
    bool takeClearFlash(Board& before, std::vector<int>& rows);

    // Dung cho kiem thu: dat san mot khoi tai vi tri bat ky.
    void setCurrent(Block* block, int px, int py) { current.reset(block); x = px; y = py; }
    Board& boardForTest() { return board; }

private:
    bool canMove(int dx, int dy) const;
    void spawn();
    void lockAndClear();
    Block* randomBlock();

    Board board;
    std::unique_ptr<Block> current;
    std::unique_ptr<Block> next;
    int x = 0, y = 0;
    int score = 0, lines = 0, level = 1;
    bool over = false, paused = false;
    std::mt19937 rng;
    Board flashBoard;
    std::vector<int> flashRows;
};
