#include "Renderer.h"
#include "Console.h"
#include <cstdio>

namespace {

const int LEFT_X  = 1;                              // khung phim ben trai (x = 1..24)
const int LEFT_W  = 24;
const int BOARD_X = 26;                             // ban choi o giua (x = 26..49)
const int BOARD_Y = 1;
const int RIGHT_X = 52;                             // khung thong tin ben phai (x = 52..71)
const int RIGHT_W = 20;
const int INNER_X = BOARD_X + 2;                    // mep trong cua ban choi (bo vien)
const int INNER_W = (Board::W - 2) * 2;             // 20 ky tu
const int FRAME   = GRAY;                           // mau vien khung
const int LABEL   = LIGHT_AQUA;                     // mau tieu de

// Mau cua tung loai khoi theo bang mau o Muc 3.8.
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

// Lam sang (percent > 0) hoac lam toi (percent < 0) mot ma mau 0xRRGGBB.
unsigned shade(unsigned rgb, int percent) {
    unsigned out = 0;
    for (int shift = 16; shift >= 0; shift -= 8) {
        int v = (rgb >> shift) & 0xFF;
        v = percent > 0 ? v + (255 - v) * percent / 100 : v * (100 + percent) / 100;
        out |= (unsigned)v << shift;
    }
    return out;
}

// So ky tu hien tren man hinh cua chuoi UTF-8 (chu co dau chiem nhieu byte).
int textWidth(const char* s) {
    int n = 0;
    for (; *s; ++s)
        if (((unsigned char)*s & 0xC0) != 0x80) n++;
    return n;
}

void repeat(const char* s, int n) { for (int i = 0; i < n; i++) printf("%s", s); }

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

// Khung bo goc, tieu de nam tren vien:  ╭─ TIEU DE ─────╮
void frame(int x, int y, int w, int h, const char* title) {
    console::setColor(BLACK, FRAME);
    console::gotoXY(x, y);
    printf("╭─");
    int used = 2;
    if (title && *title) {
        console::setColor(BLACK, LABEL);
        printf(" %s ", title);
        used += textWidth(title) + 2;
        console::setColor(BLACK, FRAME);
    }
    repeat("─", w - 1 - used);
    printf("╮");
    for (int i = 1; i < h - 1; i++) {
        console::gotoXY(x, y + i);         printf("│");
        console::gotoXY(x + w - 1, y + i); printf("│");
    }
    console::gotoXY(x, y + h - 1);
    printf("╰");
    repeat("─", w - 2);
    printf("╯");
}

// Mot o khoi rong 2 ky tu, ve kieu noi khoi: nua tren sang hon, goc duoi phai toi hon.
void drawBlockCell(int base) {
    if (!console::hasTrueColor()) {        // console cu: o mau phang nhu truoc
        console::setColor(base, BLACK);
        printf("  ");
        return;
    }
    unsigned b = console::rgb(base);
    unsigned light = shade(b, 35), dark = shade(b, -30);
    console::setRgb(b, light);    printf("▀");
    console::setRgb(dark, light); printf("▀");
}

// Khoi bong: cung mau khoi dang roi nhung chi la vien mo.
void drawGhostCell(int base) {
    console::setColor(BOARD_BG, base);
    printf("░░");
}

void drawCell(char c, int override = -1) {
    if (c == ' ') {
        console::setColor(BOARD_BG, GRID);
        printf(" ·");
    } else if (c == '#') {
        console::setColor(GRAY, GRAY);
        printf("  ");
    } else {
        drawBlockCell(override >= 0 ? override : colorOf(c));
    }
}

void drawBoardCells(const Board& board, const Game* game, int greyFrom = Board::H, const std::vector<int>* flash = nullptr) {
    bool live = game && !game->isOver();
    int ghostY = live ? game->ghostY() : 0;
    for (int i = 0; i < Board::H; i++) {
        bool white = false;
        if (flash)
            for (int r : *flash) if (r == i) white = true;
        console::gotoXY(BOARD_X, BOARD_Y + i);
        for (int j = 0; j < Board::W; j++) {
            char c = board.at(i, j);
            bool ghost = false;
            if (live) {
                const Block& cur = game->getCurrent();
                int bj = j - game->getX();
                int bi = i - game->getY(), gi = i - ghostY;
                if (bj >= 0 && bj < Block::SIZE) {
                    if (bi >= 0 && bi < Block::SIZE && cur.filled(bi, bj))
                        c = cur.cell(bi, bj);
                    else if (c == ' ' && gi >= 0 && gi < Block::SIZE && cur.filled(gi, bj))
                        ghost = true;
                }
            }
            if (ghost)                            drawGhostCell(colorOf(game->getCurrent().symbol()));
            else if (white && c != '#')           drawCell(c, WHITE);
            else if (i >= greyFrom && c != ' ')   drawCell(c, GRAY);
            else                                  drawCell(c);
        }
    }
}

void drawKeysPanel() {
    frame(LEFT_X, 1, LEFT_W, 11, "PHÍM");
    const char* keys[] = {
        "← →  A D   di chuyển",
        "↑    W     xoay",
        "↓    S X   rơi nhanh",
        "Space      thả thẳng",
        "P    Esc   tạm dừng",
        "R          chơi lại",
        "Q          về menu",
    };
    for (int k = 0; k < 7; k++) text(LEFT_X + 2, 3 + k, keys[k], LEFT_W - 4);
}

void drawNext(const Game& game) {
    frame(RIGHT_X, 1, RIGHT_W, 6, "TIẾP THEO");
    const Block& next = game.getNext();
    int x0 = RIGHT_X + (RIGHT_W - Block::SIZE * 2) / 2;
    for (int i = 0; i < 2; i++) {          // moi khoi luc moi sinh chi nam o 2 hang dau
        console::gotoXY(RIGHT_X + 1, 3 + i);
        console::setColor(BLACK, BLACK);
        repeat(" ", RIGHT_W - 2);
        console::gotoXY(x0, 3 + i);
        for (int j = 0; j < Block::SIZE; j++) {
            if (next.filled(i, j)) drawBlockCell(colorOf(next.cell(i, j)));
            else { console::setColor(BLACK, BLACK); printf("  "); }
        }
    }
}

void drawStat(int y, const char* label, int value, int valueColor = WHITE) {
    char buf[16];
    snprintf(buf, sizeof buf, "%d", value);
    text(RIGHT_X + 2, y, label, RIGHT_W - 4, BLACK, LIGHT_GRAY);
    text(RIGHT_X + 2, y + 1, buf, RIGHT_W - 4, BLACK, valueColor);
}

// Hop thong bao nam giua ban choi, co vien bo goc cung mau nen.
void boxTop(int y, int bg, int fg) {
    console::setColor(bg, fg);
    console::gotoXY(INNER_X, y);
    printf("╭"); repeat("─", INNER_W - 2); printf("╮");
}
void boxBottom(int y, int bg, int fg) {
    console::setColor(bg, fg);
    console::gotoXY(INNER_X, y);
    printf("╰"); repeat("─", INNER_W - 2); printf("╯");
}
// boxBg: mau nen cua hop (vien), bg: mau nen cua dong chu (vd. nut dang chon mau vang).
void boxLine(int y, const char* s, int bg, int fg, int border, int boxBg = -1) {
    if (boxBg < 0) boxBg = bg;
    console::setColor(boxBg, border);
    console::gotoXY(INNER_X, y);              printf("│");
    centered(INNER_X + 1, y, s, INNER_W - 2, bg, fg);
    console::setColor(boxBg, border);
    console::gotoXY(INNER_X + INNER_W - 1, y); printf("│");
}

void boardBox(int y, const char* line1, const char* line2, int bg, int fg) {
    boxTop(y, bg, fg);
    boxLine(y + 1, line1, bg, fg, fg);
    boxLine(y + 2, line2, bg, fg, fg);
    boxBottom(y + 3, bg, fg);
}

void waitHint(int y) {
    text(4, y, "Nhấn phím bất kỳ để quay lại", 40, BLACK, GRAY);
}

// Logo kieu "ANSI Shadow": net chu bang khoi dac, bong do bang ky tu vien (mau toi hon).
const char* LOGO[9][6] = {
    { " ██████╗ ", "██╔═══██╗", "██║   ██║", "██║▄▄ ██║", "╚██████╔╝", " ╚══▀▀═╝ " },   // Q
    { "██╗   ██╗", "██║   ██║", "██║   ██║", "██║   ██║", "╚██████╔╝", " ╚═════╝ " },   // U
    { " █████╗ ",  "██╔══██╗",  "███████║",  "██╔══██║",  "██║  ██║",  "╚═╝  ╚═╝"  },   // A
    { "██████╗ ",  "██╔══██╗",  "██║  ██║",  "██║  ██║",  "██████╔╝",  "╚═════╝ "  },   // D
    { "███████╗",  "██╔════╝",  "███████╗",  "╚════██║",  "███████║",  "╚══════╝"  },   // S
    { "████████╗", "╚══██╔══╝", "   ██║   ", "   ██║   ", "   ██║   ", "   ╚═╝   " },   // T
    { " █████╗ ",  "██╔══██╗",  "███████║",  "██╔══██║",  "██║  ██║",  "╚═╝  ╚═╝"  },   // A
    { " ██████╗",  "██╔════╝",  "██║     ",  "██║     ",  "╚██████╗",  " ╚═════╝"  },   // C
    { "██╗  ██╗",  "██║ ██╔╝",  "█████╔╝ ",  "██╔═██╗ ",  "██║  ██╗",  "╚═╝  ╚═╝"  },   // K
};
const int LOGO_ROWS = 6;

// In mot dong cua mot chu: ky tu khoi (█ ▄ ▀) mau sang, ky tu vien (bong) mau toi.
void logoRow(const char* s, int color) {
    unsigned bright = console::rgb(color), shadow = shade(bright, -55);
    unsigned bg = console::rgb(BLACK);
    bool tc = console::hasTrueColor();
    while (*s) {
        int len = 1;
        while ((s[len] & 0xC0) == 0x80) len++;            // do dai mot ky tu UTF-8
        bool solid = (unsigned char)s[0] == 0xE2 && (unsigned char)s[1] == 0x96;   // U+2580..U+25BF: khoi
        if (tc) console::setRgb(bg, solid ? bright : shadow);
        else    console::setColor(BLACK, solid ? color : GRAY);
        printf("%.*s", len, s);
        s += len;
    }
}

// Ve mot khoi Tetromino nho (hinh dang luc moi sinh, 2 hang dau cua o 4x4), moi o kieu noi khoi.
int drawPiece(int type, int x, int y, bool draw) {
    Block* b = createBlock(type);
    int left = Block::SIZE, right = -1;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < Block::SIZE; j++)
            if (b->filled(i, j)) { if (j < left) left = j; if (j > right) right = j; }
    if (draw)
        for (int i = 0; i < 2; i++)
            for (int j = left; j <= right; j++) {
                if (!b->filled(i, j)) continue;
                console::gotoXY(x + (j - left) * 2, y + i);
                drawBlockCell(colorOf(b->symbol()));
            }
    delete b;
    return (right - left + 1) * 2;                        // so ky tu chieu ngang
}

void title(int y) {
    const char order[] = "IOTSZJLIO";
    int width = 0;
    for (int k = 0; k < 9; k++) width += textWidth(LOGO[k][0]);
    int x0 = (console::COLS - width) / 2;
    for (int r = 0; r < LOGO_ROWS; r++) {
        console::gotoXY(x0, y + r);
        for (int k = 0; k < 9; k++) logoRow(LOGO[k][r], colorOf(order[k]));
    }

    // Bay khoi Tetromino I O T S Z J L xep thanh hang ben duoi logo.
    const int gap = 2;
    int total = -gap;
    for (int t = 0; t < BLOCK_COUNT; t++) total += drawPiece(t, 0, 0, false) + gap;
    int x = (console::COLS - total) / 2;
    for (int t = 0; t < BLOCK_COUNT; t++) x += drawPiece(t, x, y + LOGO_ROWS + 1, true) + gap;
    console::resetColor();
}

// Nut lon cao 3 dong: dong tren va duoi dung ▄ ▀ nen nut trong nhu vien bo tron, chu o giua.
void button(int y, const char* label, bool selected) {
    const int w = 30, x = (console::COLS - w) / 2;
    int fill = selected ? YELLOW : BOARD_BG;
    console::setColor(BLACK, fill);
    console::gotoXY(x, y);     repeat("▄", w);
    centered(x, y + 1, label, w, fill, selected ? BLACK : WHITE);
    console::setColor(BLACK, fill);
    console::gotoXY(x, y + 2); repeat("▀", w);
}

}

namespace renderer {
const int      OV_W     = 30;
const int      OV_H     = 18;
const int      OV_Y     = 3;                // hộp nằm giữa theo chiều dọc: dòng 3..20
const int      OV_BG    = BOARD_BG;
const int      OV_EDGE  = LIGHT_GRAY;
const unsigned OV_COLOR = 0x0F1020;         // màu lớp phủ #0F1020

int ovX() { return (console::COLS - OV_W) / 2; }

// Trộn màu rgb với màu phủ over theo pct% (pct = 70 -> lớp phủ 70%).
unsigned blend(unsigned rgb, unsigned over, int pct) {
    unsigned out = 0;
    for (int shift = 16; shift >= 0; shift -= 8) {
        int c = (rgb >> shift) & 0xFF, o = (over >> shift) & 0xFF;
        out |= (unsigned)(c * (100 - pct) / 100 + o * pct / 100) << shift;
    }
    return out;
}

// Một ô bàn chơi bị phủ tối pct%. Chỉ dùng khi console có true color.
void dimCell(char c, int pct) {
    if (c == ' ') {
        console::setRgb(blend(console::rgb(BOARD_BG), OV_COLOR, pct),
                        blend(console::rgb(GRID),     OV_COLOR, pct));
        printf(" ·");
    } else if (c == '#') {
        unsigned g = blend(console::rgb(GRAY), OV_COLOR, pct);
        console::setRgb(g, g);
        printf("  ");
    } else {
        unsigned b = console::rgb(colorOf(c));
        unsigned light = shade(b, 35), dark = shade(b, -30);
        console::setRgb(blend(b, OV_COLOR, pct),    blend(light, OV_COLOR, pct)); printf("▀");
        console::setRgb(blend(dark, OV_COLOR, pct), blend(light, OV_COLOR, pct)); printf("▀");
    }
}

void dimBoard(const Board& board, int pct) {
    for (int i = 0; i < Board::H; i++) {
        console::gotoXY(BOARD_X, BOARD_Y + i);
        for (int j = 0; j < Board::W; j++) dimCell(board.at(i, j), pct);
    }
}

// Khung hộp bo góc, nền đặc. Dùng cho cả hiệu ứng mở hộp lẫn khung cuối.
void ovFrame(int top, int h) {
    int x = ovX();
    console::setColor(OV_BG, OV_EDGE);
    console::gotoXY(x, top);
    printf("╭"); repeat("─", OV_W - 2); printf("╮");
    for (int i = 1; i < h - 1; i++) {
        console::gotoXY(x, top + i);
        printf("│"); repeat(" ", OV_W - 2); printf("│");
    }
    console::gotoXY(x, top + h - 1);
    printf("╰"); repeat("─", OV_W - 2); printf("╯");
}

// Hàng thông số: nhãn sát trái, giá trị sát phải.
void ovStat(int y, const char* label, int value) {
    char buf[16];
    snprintf(buf, sizeof buf, "%d", value);
    int x = ovX();
    text(x + 3, y, label, 10, OV_BG, GRAY);
    text(x + OV_W - 3 - textWidth(buf), y, buf, textWidth(buf), OV_BG, WHITE);
}

// Nút 3 dòng kiểu nút menu (▄ ▀). Chọn = vàng, không chọn = xám.
void ovButton(int bx, int y, const char* label, bool selected) {
    const int w = 12;
    int fill = selected ? YELLOW : GRAY;
    console::setColor(OV_BG, fill);
    console::gotoXY(bx, y);     repeat("▄", w);
    centered(bx, y + 1, label, w, fill, selected ? BLACK : WHITE);
    console::setColor(OV_BG, fill);
    console::gotoXY(bx, y + 2); repeat("▀", w);
}

void drawMenu(int selected) {
    const char* items[MENU_ITEMS] = { "Bắt đầu", "Điểm cao", "Hướng dẫn", "Thoát" };
    title(1);
    // Mau vang chi dung cho nut dang duoc chon (Muc 3.8).
    for (int k = 0; k < MENU_ITEMS; k++) button(11 + 3 * k, items[k], k == selected);
    // Dong cuoi: ten nhom (trai), goi y phim (giua), phien ban (phai).
    text(2, 24, "Nhóm Năm Anh Tày · SS004.R11", 30, BLACK, GRAY);
    text(32, 24, "↑ ↓ chọn · Enter xác nhận", 38, BLACK, LIGHT_GRAY);
    text(73, 24, "v0.2", 5, BLACK, GRAY);
}

void drawHelp() {
    frame(2, 1, 76, 17, "HƯỚNG DẪN");
    const int W = 70;
    text(4, 3, "Xếp các khối rơi xuống cho kín hàng ngang. Hàng đầy sẽ biến mất.", W);
    text(4, 4, "Thua khi khối mới không còn chỗ ở đỉnh bàn chơi.", W);
    text(4, 6,  "← →  hoặc  A D      di chuyển trái, phải", W);
    text(4, 7,  "↑    hoặc  W        xoay khối", W);
    text(4, 8,  "↓    hoặc  S X      rơi nhanh", W);
    text(4, 9,  "Space               thả thẳng xuống đáy", W);
    text(4, 10, "P    hoặc  Esc      tạm dừng / chơi tiếp", W);
    text(4, 11, "R                   chơi lại", W);
    text(4, 12, "Q                   về menu", W);
    text(4, 13, "M                   tắt / bật âm thanh", W);
    text(4, 15, "Xoá 1 / 2 / 3 / 4 hàng cùng lúc: 100 / 300 / 500 / 800 điểm × cấp độ.", W);
    text(4, 16, "Cứ 10 hàng lên 1 cấp. Mỗi cấp khối rơi nhanh thêm 0,1 giây.", W);
    waitHint(19);
}

void drawHighScore(int best) {
    char buf[32];
    snprintf(buf, sizeof buf, "%d", best);
    frame(2, 1, 40, 7, "ĐIỂM CAO");
    text(4, 3, "Kỷ lục trên máy này:", 34);
    text(4, 5, buf, 34, BLACK, YELLOW);
    waitHint(9);
}

void drawGame(const Game& game, int best, bool levelBanner) {
    drawKeysPanel();
    drawBoardCells(game.getBoard(), &game);

    drawNext(game);
    frame(RIGHT_X, 7, RIGHT_W, 14, "THÔNG TIN");
    drawStat(9,  "ĐIỂM",    game.getScore(), YELLOW);
    drawStat(12, "CẤP ĐỘ",  game.getLevel());
    drawStat(15, "SỐ HÀNG", game.getLines());
    drawStat(18, "KỶ LỤC",  best > game.getScore() ? best : game.getScore());
    text(RIGHT_X + 2, 22, "QUADSTACK v0.2", RIGHT_W - 2, BLACK, GRAY);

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

void drawGameOverFade(const Game& game) {
    if (!console::hasTrueColor()) {
        drawBoardCells(game.getBoard(), nullptr, 0);
        console::resetColor();
        return;
    }
    const int steps[] = { 20, 40, 55, 70 };
    for (int pct : steps) {
        dimBoard(game.getBoard(), pct);
        console::resetColor();
        fflush(stdout);
        console::sleepMs(40);
    }
}
void drawGameOverOpen() {
    for (int y = 0; y < 24; y++) {
        text(0, y, "", BOARD_X, BLACK);
        text(BOARD_X + Board::W * 2, y, "", console::COLS - (BOARD_X + Board::W * 2), BLACK);
    }
    int cy = OV_Y + OV_H / 2;
    for (int h = 3; h < OV_H; h += 3) {
        ovFrame(cy - h / 2, h);
        fflush(stdout);
        console::sleepMs(25);
    }
    ovFrame(OV_Y, OV_H);
    console::resetColor();
}
void drawGameOverRecord(bool newRecord, int best, bool blinkOn) {
    int x = ovX(), y = OV_Y + 8;
    for (int r = 0; r < 3; r++) text(x + 1, y + r, "", OV_W - 2, OV_BG, OV_EDGE);

    if (newRecord) {
        const int w = 19;
        int bx = x + (OV_W - w) / 2;
        int c = blinkOn ? YELLOW : ORANGE;
        console::setColor(OV_BG, c);
        console::gotoXY(bx, y);     printf("╭"); repeat("─", w - 2); printf("╮");
        console::gotoXY(bx, y + 1); printf("│");
        centered(bx + 1, y + 1, "♦ KỶ LỤC MỚI! ♦", w - 2, OV_BG, c);
        console::setColor(OV_BG, c);
        printf("│");
        console::gotoXY(bx, y + 2); printf("╰"); repeat("─", w - 2); printf("╯");
    } else {
        char buf[40];
        snprintf(buf, sizeof buf, "Điểm kỷ lục: %d", best);
        centered(x + 1, y + 1, buf, OV_W - 2, OV_BG, LIGHT_GRAY);
    }
    console::resetColor();
}
void drawGameOverButtons(int selected) {
    int x = ovX(), y = OV_Y + 12;
    const int bw = 12, gap = 2;
    int bx = x + (OV_W - (bw * 2 + gap)) / 2;
    ovButton(bx,            y, "CHƠI LẠI", selected == 0);
    ovButton(bx + bw + gap, y, "VỀ MENU",  selected == 1);
    centered(x + 1, OV_Y + 16, selected == 0 ? "Nhấn Enter để chơi lại"
                                             : "Nhấn Enter để về menu",
             OV_W - 2, OV_BG, GRAY);
    console::resetColor();
}
void drawGameOver(const Game& game, bool newRecord, int selected, int best, bool blinkOn) {
    int x = ovX();
    ovFrame(OV_Y, OV_H);
    centered(x + 1, OV_Y + 2, "THUA RỒI!", OV_W - 2, OV_BG, LIGHT_RED);
    ovStat(OV_Y + 4, "Điểm",    game.getScore());
    ovStat(OV_Y + 5, "Cấp độ",  game.getLevel());
    ovStat(OV_Y + 6, "Số hàng", game.getLines());
    drawGameOverRecord(newRecord, best, blinkOn);
    drawGameOverButtons(selected);
    console::resetColor();
}

}
