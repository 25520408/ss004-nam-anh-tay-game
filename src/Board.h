#pragma once
#include <vector>
#include "Block.h"

// Bang choi 10 x 20 o, bao quanh bang mot vien '#'. Chi luu cac khoi da roi xong;
// khoi dang roi do Game giu rieng.
class Board {
public:
    static const int H = 22;   // 20 hang choi + 2 hang vien
    static const int W = 12;   // 10 cot choi + 2 cot vien

    Board();
    void init();

    char at(int row, int col) const { return cells[row][col]; }
    void set(int row, int col, char c) { cells[row][col] = c; }

    bool canPlace(const Block& block, int x, int y) const;
    void lock(const Block& block, int x, int y);   // block2Board trong code goc
    bool isFull(int row) const;
    std::vector<int> fullRows() const;              // cac hang day, dung de ve hieu ung nhay
    int removeLines();                              // tra ve so hang da xoa

private:
    char cells[H][W];
};
