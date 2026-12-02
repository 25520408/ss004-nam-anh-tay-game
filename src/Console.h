#pragma once

// Cac ham lam viec voi cua so console cua Windows (vi tri con tro, mau, ban phim).
enum Key {
    KEY_NONE, KEY_LEFT, KEY_RIGHT, KEY_ROTATE, KEY_SOFT_DROP, KEY_HARD_DROP,
    KEY_PAUSE, KEY_RESTART, KEY_QUIT, KEY_ENTER, KEY_OTHER, KEY_MUTE
};

// 16 mau cua console Windows, dung cho ca mau chu va mau nen.
enum Color {
    BLACK = 0, BLUE = 1, GREEN = 2, AQUA = 3, RED = 4, PURPLE = 5, ORANGE = 6, LIGHT_GRAY = 7,
    GRAY = 8, LIGHT_BLUE = 9, LIGHT_GREEN = 10, LIGHT_AQUA = 11, LIGHT_RED = 12,
    LIGHT_PURPLE = 13, YELLOW = 14, WHITE = 15,
    // Hai mau them, chi hien dung khi console ho tro mau 24-bit (Windows 10 tro len).
    BOARD_BG = 16,   // nen ban choi #1A1B2E
    GRID = 17        // cham luoi #2E3050
};

namespace console {
    const int COLS = 80;               // kich thuoc cua so co dinh
    const int ROWS = 25;

    void init();                       // bat UTF-8, mau 24-bit, co dinh cua so, an con tro
    void gotoXY(int x, int y);
    void setColor(int background, int foreground);
    bool hasTrueColor();               // console co nhan mau 24-bit khong
    unsigned rgb(int color);           // ma mau 0xRRGGBB cua mot mau trong bang
    void setRgb(unsigned background, unsigned foreground);   // chi dung khi hasTrueColor()
    void resetColor();
    void clear();
    Key readKey();                     // KEY_NONE neu chua bam phim nao
    void sleepMs(int ms);
    void restore();                    // tra cua so ve nhu cu khi thoat game
}
