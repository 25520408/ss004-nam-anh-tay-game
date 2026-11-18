#pragma once

// Cac ham lam viec voi cua so console cua Windows (vi tri con tro, mau, ban phim).
enum Key {
    KEY_NONE, KEY_LEFT, KEY_RIGHT, KEY_ROTATE, KEY_SOFT_DROP, KEY_HARD_DROP,
    KEY_PAUSE, KEY_RESTART, KEY_QUIT, KEY_ENTER, KEY_OTHER
};

namespace console {
    void init();                       // an con tro, xoa man hinh
    void gotoXY(int x, int y);
    void setColor(int background, int foreground);
    void resetColor();
    void clear();
    Key readKey();                     // KEY_NONE neu chua bam phim nao
    void sleepMs(int ms);
}
