#pragma once

// Cac ham lam viec voi cua so console cua Windows (vi tri con tro, mau, ban phim).
enum Key {
    KEY_NONE, KEY_LEFT, KEY_RIGHT, KEY_ROTATE, KEY_SOFT_DROP, KEY_HARD_DROP,
    KEY_PAUSE, KEY_RESTART, KEY_QUIT, KEY_ENTER, KEY_OTHER
};

// 16 mau cua console Windows, dung cho ca mau chu va mau nen.
enum Color {
    BLACK = 0, BLUE = 1, GREEN = 2, AQUA = 3, RED = 4, PURPLE = 5, ORANGE = 6, LIGHT_GRAY = 7,
    GRAY = 8, LIGHT_BLUE = 9, LIGHT_GREEN = 10, LIGHT_AQUA = 11, LIGHT_RED = 12,
    LIGHT_PURPLE = 13, YELLOW = 14, WHITE = 15
};

namespace console {
    void init();                       // bat UTF-8, an con tro, xoa man hinh
    void gotoXY(int x, int y);
    void setColor(int background, int foreground);
    void resetColor();
    void clear();
    Key readKey();                     // KEY_NONE neu chua bam phim nao
    void sleepMs(int ms);
}
