#include "Renderer.h"
#include "Console.h"
#include <cstdio>

namespace {

const int BOARD_X = 2;                                // vi tri goc bang choi tren console
const int BOARD_Y = 1;
const int PANEL_X = BOARD_X + Board::W * 2 + 3;       // cot bat dau bang thong tin ben phai

// Mau nen theo bang mau 16 mau cua console Windows.
int colorOf(char c) {
    switch (c) {
        case 'I': return 11;   // xanh ngoc
        case 'O': return 14;   // vang
        case 'T': return 13;   // tim
        case 'S': return 10;   // xanh la
        case 'Z': return 12;   // do
        case 'J': return 9;    // xanh duong
        case 'L': return 6;    // cam
        case '#': return 8;    // vien xam
        default:  return 0;
    }
}

// Moi o ve bang 2 ky tu de nhin vuong (ky tu console cao gap doi be ngang).
void drawCell(char c) {
    if (c == ' ') {
        console::setColor(0, 8);
        printf(" .");
    } else {
        console::setColor(colorOf(c), 0);
        printf("  ");
    }
}

void text(int x, int y, const char* s) {
    console::resetColor();
    console::gotoXY(x, y);
    printf("%-30s", s);
}

void number(int x, int y, const char* label, int value) {
    char buf[40];
    snprintf(buf, sizeof buf, "%-8s%8d", label, value);
    text(x, y, buf);
}

void drawBoard(const Game& game) {
    const Board& board = game.getBoard();
    const Block& cur = game.getCurrent();
    for (int i = 0; i < Board::H; i++) {
        console::gotoXY(BOARD_X, BOARD_Y + i);
        for (int j = 0; j < Board::W; j++) {
            char c = board.at(i, j);
            int bi = i - game.getY(), bj = j - game.getX();
            if (!game.isOver() && bi >= 0 && bi < Block::SIZE && bj >= 0 && bj < Block::SIZE && cur.filled(bi, bj))
                c = cur.cell(bi, bj);
            drawCell(c);
        }
    }
}

void drawNext(const Game& game) {
    text(PANEL_X, 7, "NEXT");
    const Block& next = game.getNext();
    for (int i = 0; i < Block::SIZE; i++) {
        console::gotoXY(PANEL_X, 8 + i);
        for (int j = 0; j < Block::SIZE; j++) {
            if (next.filled(i, j)) { console::setColor(colorOf(next.cell(i, j)), 0); printf("  "); }
            else                   { console::resetColor(); printf("  "); }
        }
    }
}

void drawMessage(const char* line1, const char* line2) {
    int x = BOARD_X + 2, y = BOARD_Y + Board::H / 2 - 1;
    console::setColor(15, 0);
    console::gotoXY(x, y);     printf("%-20s", "");
    console::gotoXY(x, y + 1); printf("  %-18s", line1);
    console::gotoXY(x, y + 2); printf("  %-18s", line2);
    console::gotoXY(x, y + 3); printf("%-20s", "");
    console::resetColor();
}

}

namespace renderer {

void drawMenu() {
    console::clear();
    console::setColor(0, 11);
    console::gotoXY(4, 3); printf("+-----------------------------+");
    console::gotoXY(4, 4); printf("|     Q U A D S T A C K       |");
    console::gotoXY(4, 5); printf("+-----------------------------+");
    console::resetColor();
    text(4, 9,  "Nhom Nam Anh Tay - SS004.R11 - UIT");
    text(4, 11, "ENTER  : bat dau choi");
    text(4, 12, "Q      : thoat");
    text(4, 14, "Dieu khien trong game:");
    text(6, 15, "A D  / <- ->  : sang trai, phai");
    text(6, 16, "W    / ^      : xoay khoi");
    text(6, 17, "S X  / v      : roi nhanh");
    text(6, 18, "Space         : tha roi xuong day");
    text(6, 19, "P             : tam dung");
    text(6, 20, "R             : choi lai");
}

void drawGame(const Game& game) {
    drawBoard(game);

    console::setColor(0, 11);
    console::gotoXY(PANEL_X, 1);
    printf("Q U A D S T A C K");
    number(PANEL_X, 3, "SCORE", game.getScore());
    number(PANEL_X, 4, "LEVEL", game.getLevel());
    number(PANEL_X, 5, "LINES", game.getLines());
    drawNext(game);

    text(PANEL_X, 14, "A D / <- ->   di chuyen");
    text(PANEL_X, 15, "W / ^         xoay");
    text(PANEL_X, 16, "S X / v       roi nhanh");
    text(PANEL_X, 17, "Space         tha xuong");
    text(PANEL_X, 18, "P tam dung   R choi lai");
    text(PANEL_X, 19, "Q ve menu");

    if (game.isOver())        drawMessage("GAME OVER", "R: choi lai");
    else if (game.isPaused()) drawMessage("TAM DUNG", "P: choi tiep");
}

}
