#include "Board.h"

Board::Board() { init(); }

void Board::init() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            cells[i][j] = (i == 0 || i == H - 1 || j == 0 || j == W - 1) ? '#' : ' ';
}

bool Board::canPlace(const Block& block, int x, int y) const {
    for (int i = 0; i < Block::SIZE; i++)
        for (int j = 0; j < Block::SIZE; j++)
            if (block.filled(i, j)) {
                int row = y + i, col = x + j;
                if (row < 0 || row >= H || col < 0 || col >= W) return false;
                if (cells[row][col] != ' ') return false;
            }
    return true;
}

void Board::lock(const Block& block, int x, int y) {
    for (int i = 0; i < Block::SIZE; i++)
        for (int j = 0; j < Block::SIZE; j++)
            if (block.filled(i, j))
                cells[y + i][x + j] = block.cell(i, j);
}

bool Board::isFull(int row) const {
    for (int j = 1; j < W - 1; j++)
        if (cells[row][j] == ' ') return false;
    return true;
}

std::vector<int> Board::fullRows() const {
    std::vector<int> rows;
    for (int i = 1; i < H - 1; i++)
        if (isFull(i)) rows.push_back(i);
    return rows;
}

int Board::removeLines() {
    int removed = 0;
    for (int i = H - 2; i > 0; i--) {
        if (!isFull(i)) continue;

        // Keo cac hang phia tren xuong, khong dung vao vien tren cung.
        for (int ii = i; ii > 1; ii--)
            for (int j = 1; j < W - 1; j++)
                cells[ii][j] = cells[ii - 1][j];
        for (int j = 1; j < W - 1; j++) cells[1][j] = ' ';

        removed++;
        i++;   // kiem tra lai hang vua keo xuong
    }
    return removed;
}
