#include "Block.h"

Block::Block(char symbol, const char* r0, const char* r1, const char* r2, const char* r3) : sym(symbol) {
    const char* rows[SIZE] = { r0, r1, r2, r3 };
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            shape[i][j] = rows[i][j];
}

void Block::rotateSquare(int n, bool clockwise) {
    char tmp[SIZE][SIZE];
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            tmp[i][j] = ' ';
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (clockwise) tmp[j][n - 1 - i] = shape[i][j];
            else           tmp[n - 1 - j][i] = shape[i][j];
        }
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            shape[i][j] = tmp[i][j];
}

void Block::rotate()     { rotateSquare(3, true); }
void Block::rotateBack() { rotateSquare(3, false); }

IBlock::IBlock() : Block('I', "    ", "IIII", "    ", "    ") {}
void IBlock::rotate()     { rotateSquare(4, true); }
void IBlock::rotateBack() { rotateSquare(4, false); }

OBlock::OBlock() : Block('O', " OO ", " OO ", "    ", "    ") {}
TBlock::TBlock() : Block('T', " T  ", "TTT ", "    ", "    ") {}
SBlock::SBlock() : Block('S', " SS ", "SS  ", "    ", "    ") {}
ZBlock::ZBlock() : Block('Z', "ZZ  ", " ZZ ", "    ", "    ") {}
JBlock::JBlock() : Block('J', "J   ", "JJJ ", "    ", "    ") {}
LBlock::LBlock() : Block('L', "  L ", "LLL ", "    ", "    ") {}

Block* createBlock(int type) {
    switch (type) {
        case BLOCK_I: return new IBlock();
        case BLOCK_O: return new OBlock();
        case BLOCK_T: return new TBlock();
        case BLOCK_S: return new SBlock();
        case BLOCK_Z: return new ZBlock();
        case BLOCK_J: return new JBlock();
        default:      return new LBlock();
    }
}
