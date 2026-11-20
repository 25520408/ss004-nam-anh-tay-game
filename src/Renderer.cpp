#include "Renderer.h"
#include "Console.h"
#include <cstdio>

namespace {

const int LEFT_X  = 2;                              // bang phim ben trai
const int BOARD_X = 26;                             // ban choi o giua
const int BOARD_Y = 1;
const int RIGHT_X = BOARD_X + Board::W * 2 + 3;     // thong tin ben phai
const int INNER_X = BOARD_X + 2;                    // mep trong cua ban choi (bo vien)
const int INNER_W = (Board::W - 2) * 2;             // 20 ky tu

// Mau gan nhat voi bang mau o Muc 3.8 trong 16 mau cua console.
int colorOf(char c) {
    switch (c) {
        case 'I': return LIGHT_AQUA;
        case 'O': return YELLOW;
        case 'T': return LIGHT_PURPLE;
        case 'S': return LIGHT_GREEN;
        case 'Z': return LIGHT_RED;
        case 'J': return LIGHT_BLUE;
        case 'L': return ORANGE;
        case '#': return GRAY;
        default:  return BLACK;
    }
}

// So ky tu hien tren man hinh cua chuoi UTF-8 (chu co dau chiem nhieu byte).
int textWidth(const char* s) {
    int n = 0;
    for (; *s; ++s)
        if (((unsigned char)*s & 0xC0) != 0x80) n++;
    return n;
}

// In chu tai (x, y) roi to them khoang trang cho du width, de xoa chu cu.
void text(int x, int y, const char* s, int width = 24, int bg = BLACK, int fg = LIGHT_GRAY) {
    console::setColor(bg, fg);
    console::gotoXY(x, y);
    printf("%s", s);
    for (int i = textWidth(s); i < width; i++) putchar(' ');
}

// In chu canh giua trong mot dong rong width.
void centered(int x, int y, const char* s, int width, int bg, int fg) {
    int pad = (width - textWidth(s)) / 2;
    console::setColor(bg, fg);
    console::gotoXY(x, y);
    for (int i = 0; i < pad; i++) putchar(' ');
    printf("%s", s);
    for (int i = pad + textWidth(s); i < width; i++) putchar(' ');
}

// Moi o ve bang 2 ky tu de nhin vuong (ky tu console cao gap doi be ngang).
void drawCell(char c, int bgOverride = -1) {
    if (c == ' ') {
        console::setColor(BOARD_BG, GRID);
        printf(" ·");
    } else {
        console::setColor(bgOverride >= 0 && c != '#' ? bgOverride : colorOf(c), BLACK);
        printf("  ");
    }
}

void drawBoardCells(const Board& board, const Game* game, int greyFrom = Board::H, const std::vector<int>* flash = nullptr) {
    for (int i = 0; i < Board::H; i++) {
        bool white = false;
        if (flash)
            for (int r : *flash) if (r == i) white = true;
        console::gotoXY(BOARD_X, BOARD_Y + i);
        for (int j = 0; j < Board::W; j++) {
            char c = board.at(i, j);
            if (game && !game->isOver()) {
                const Block& cur = game->getCurrent();
                int bi = i - game->getY(), bj = j - game->getX();
                if (bi >= 0 && bi < Block::SIZE && bj >= 0 && bj < Block::SIZE && cur.filled(bi, bj))
                    c = cur.cell(bi, bj);
            }
            if (white)              drawCell(c, WHITE);
            else if (i >= greyFrom) drawCell(c, GRAY);
            else                    drawCell(c);
        }
    }
}

void drawKeysPanel() {
    text(LEFT_X, 2, "PHÍM", 22, BLACK, LIGHT_AQUA);
    text(LEFT_X, 4,  "← →  A D   di chuyển", 22);
    text(LEFT_X, 5,  "↑    W     xoay", 22);
    text(LEFT_X, 6,  "↓    S X   rơi nhanh", 22);
    text(LEFT_X, 7,  "Space      thả thẳng", 22);
    text(LEFT_X, 8,  "P    Esc   tạm dừng", 22);
    text(LEFT_X, 9,  "R          chơi lại", 22);
    text(LEFT_X, 10, "Q          về menu", 22);
}

void drawNext(const Game& game) {
    text(RIGHT_X, 3, "TIẾP THEO", 16, BLACK, LIGHT_AQUA);
    const Block& next = game.getNext();
    for (int i = 0; i < Block::SIZE; i++) {
        console::gotoXY(RIGHT_X, 4 + i);
        for (int j = 0; j < Block::SIZE; j++) {
            if (next.filled(i, j)) console::setColor(colorOf(next.cell(i, j)), BLACK);
            else                   console::setColor(BLACK, BLACK);
            printf("  ");
        }
    }
}

void drawStat(int y, const char* label, int value, int valueColor = WHITE) {
    char buf[16];
    snprintf(buf, sizeof buf, "%d", value);
    text(RIGHT_X, y, label, 16, BLACK, LIGHT_AQUA);
    text(RIGHT_X, y + 1, buf, 16, BLACK, valueColor);
}

// Hop thong bao nam giua ban choi.
void boardBox(int y, const char* line1, const char* line2, int bg, int fg) {
    centered(INNER_X, y,     "",    INNER_W, bg, fg);
    centered(INNER_X, y + 1, line1, INNER_W, bg, fg);
    centered(INNER_X, y + 2, line2, INNER_W, bg, fg);
    centered(INNER_X, y + 3, "",    INNER_W, bg, fg);
}

void waitHint(int y) {
    text(4, y, "Nhấn phím bất kỳ để quay lại", 40, BLACK, GRAY);
}

void title(int y) {
    centered(0, y,     "╔═══════════════════════════╗", 76, BLACK, LIGHT_AQUA);
    centered(0, y + 1, "║    Q U A D S T A C K      ║", 76, BLACK, LIGHT_AQUA);
    centered(0, y + 2, "╚═══════════════════════════╝", 76, BLACK, LIGHT_AQUA);
    // Hang khoi trang tri, moi khoi mot mau.
    const char deco[] = "IOTSZJL";
    console::gotoXY(76 / 2 - 7, y + 4);
    for (int k = 0; k < 7; k++) { console::setColor(colorOf(deco[k]), BLACK); printf("  "); }
    console::resetColor();
}

}

namespace renderer {

void drawMenu(int selected) {
    const char* items[MENU_ITEMS] = { "Bắt đầu", "Điểm cao", "Hướng dẫn", "Thoát" };
    title(2);
    for (int k = 0; k < MENU_ITEMS; k++) {
        // Mau vang chi dung cho nut dang duoc chon (Muc 3.8).
        if (k == selected) centered(28, 10 + 2 * k, items[k], 20, YELLOW, BLACK);
        else               centered(28, 10 + 2 * k, items[k], 20, BLACK, WHITE);
    }
    centered(0, 19, "↑ ↓ chọn   ·   Enter xác nhận", 76, BLACK, GRAY);
    text(2, 22, "Nhóm Năm Anh Tày · SS004.R11", 40, BLACK, GRAY);
    text(66, 22, "v0.2", 8, BLACK, GRAY);
}

void drawHelp() {
    text(4, 2, "HƯỚNG DẪN", 40, BLACK, LIGHT_AQUA);
    text(4, 4, "Xếp các khối rơi xuống cho kín hàng ngang. Hàng đầy sẽ biến mất.", 72);
    text(4, 5, "Thua khi khối mới không còn chỗ ở đỉnh bàn chơi.", 72);
    text(4, 7,  "← →  hoặc  A D      di chuyển trái, phải", 72);
    text(4, 8,  "↑    hoặc  W        xoay khối", 72);
    text(4, 9,  "↓    hoặc  S X      rơi nhanh", 72);
    text(4, 10, "Space               thả thẳng xuống đáy", 72);
    text(4, 11, "P    hoặc  Esc      tạm dừng / chơi tiếp", 72);
    text(4, 12, "R                   chơi lại", 72);
    text(4, 13, "Q                   về menu", 72);
    text(4, 15, "Xoá 1 / 2 / 3 / 4 hàng cùng lúc: 100 / 300 / 500 / 800 điểm × cấp độ.", 72);
    text(4, 16, "Cứ 10 hàng lên 1 cấp. Cấp 1 rơi 1 giây một ô, mỗi cấp nhanh thêm 0,1 giây.", 72);
    waitHint(19);
}

void drawHighScore(int best) {
    char buf[32];
    snprintf(buf, sizeof buf, "%d", best);
    text(4, 2, "ĐIỂM CAO", 40, BLACK, LIGHT_AQUA);
    text(4, 4, "Kỷ lục trên máy này:", 40);
    text(4, 6, buf, 40, BLACK, YELLOW);
    waitHint(9);
}

void drawGame(const Game& game, int best, bool levelBanner) {
    drawKeysPanel();
    drawBoardCells(game.getBoard(), &game);

    text(RIGHT_X, 1, "QUADSTACK", 16, BLACK, LIGHT_AQUA);
    drawNext(game);
    drawStat(9,  "ĐIỂM",    game.getScore(), YELLOW);
    drawStat(12, "CẤP ĐỘ",  game.getLevel());
    drawStat(15, "SỐ HÀNG", game.getLines());
    drawStat(18, "KỶ LỤC",  best > game.getScore() ? best : game.getScore());

    if (game.isPaused()) {
        boardBox(9, "TẠM DỪNG", "P hoặc Esc: chơi tiếp", WHITE, BLACK);
    } else if (levelBanner) {
        char buf[24];
        snprintf(buf, sizeof buf, "CẤP %d!", game.getLevel());
        boardBox(9, buf, "", YELLOW, BLACK);
    }
    console::resetColor();
}

void drawClearFlash(const Board& before, const std::vector<int>& rows) {
    drawBoardCells(before, nullptr, Board::H, &rows);
    console::resetColor();
}

void drawGreyOut(const Game& game, int fromRow) {
    drawBoardCells(game.getBoard(), &game, fromRow);
    console::resetColor();
}

void drawGameOver(const Game& game, bool newRecord, int selected) {
    char line[32];
    int y = 5;
    centered(INNER_X, y++, "", INNER_W, RED, WHITE);
    centered(INNER_X, y++, "THUA RỒI!", INNER_W, RED, WHITE);
    centered(INNER_X, y++, "", INNER_W, RED, WHITE);
    snprintf(line, sizeof line, "Điểm     %8d", game.getScore());
    centered(INNER_X, y++, line, INNER_W, RED, WHITE);
    snprintf(line, sizeof line, "Cấp độ   %8d", game.getLevel());
    centered(INNER_X, y++, line, INNER_W, RED, WHITE);
    snprintf(line, sizeof line, "Số hàng  %8d", game.getLines());
    centered(INNER_X, y++, line, INNER_W, RED, WHITE);
    centered(INNER_X, y++, newRecord ? "KỶ LỤC MỚI!" : "", INNER_W, RED, YELLOW);
    centered(INNER_X, y++, "", INNER_W, RED, WHITE);
    const char* options[2] = { "Chơi lại", "Về menu" };
    for (int k = 0; k < 2; k++) {
        if (k == selected) centered(INNER_X, y++, options[k], INNER_W, YELLOW, BLACK);
        else               centered(INNER_X, y++, options[k], INNER_W, RED, WHITE);
    }
    centered(INNER_X, y++, "", INNER_W, RED, WHITE);
    centered(INNER_X, y++, "↑ ↓ chọn · Enter", INNER_W, RED, LIGHT_GRAY);
    centered(INNER_X, y,   "", INNER_W, RED, WHITE);
    console::resetColor();
}

}
